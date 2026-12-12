/**
 * vim: set ts=4 :
 * =============================================================================
 * SourceMod REST in Pawn Extension
 * Copyright 2017-2025 Erik Minekus
 * =============================================================================
 *
 * This program is free software: you can redistribute it and/or modify it under
 * the terms of the GNU General Public License as published by the Free Software
 * Foundation, either version 3 of the License, or (at your option) any later
 * version.
 *
 * This program is distributed in the hope that it will be useful, but WITHOUT
 * ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS
 * FOR A PARTICULAR PURPOSE.  See the GNU General Public License for more
 * details.
 *
 * You should have received a copy of the GNU General Public License along with
 * this program.  If not, see <http://www.gnu.org/licenses/>.
 */

#include "httpfilecontext.h"
#include <sys/stat.h>

// Suppress unused body and userdata parameters when discarding upload response payloads
static size_t IgnoreResponseBody(void * /*body*/, size_t size, size_t nmemb, void * /*userdata*/)
{
	return size * nmemb;
}

// Construct member std::strings directly from std::string_view arguments
HTTPFileContext::HTTPFileContext(bool isUpload, std::string_view url, std::string_view path,
	struct curl_slist *headers, IChangeableForward *forward, cell_t value,
	long connectTimeout, long maxRedirects, long timeout, curl_off_t maxSendSpeed, curl_off_t maxRecvSpeed,
	bool useBasicAuth, std::string_view username, std::string_view password)
	: isUpload(isUpload), url(url), path(path), headers(headers), forward(forward), value(value),
	connectTimeout(connectTimeout), maxRedirects(maxRedirects), timeout(timeout), maxSendSpeed(maxSendSpeed),
	maxRecvSpeed(maxRecvSpeed), useBasicAuth(useBasicAuth), username(username), password(password)
{
}

HTTPFileContext::~HTTPFileContext()
{
	forwards->ReleaseForward(forward);

	// Ensure the file handle is always closed even if the context is destroyed before OnCompleted() runs
	if (file != nullptr)
	{
		fclose(file);
		file = nullptr;
	}

	// Guard curl_easy_cleanup in case this context is destroyed prior to InitCurl()
	if (curl != nullptr)
	{
		curl_easy_cleanup(curl);
		curl = nullptr;
	}

	SecureFreeHeaders(headers);
	SecureClearString(username);
	SecureClearString(password);
}


bool HTTPFileContext::InitCurl()
{
	curl = curl_easy_init();
	if (curl == nullptr)
	{
		smutils->LogError(myself, "Could not initialize cURL easy handle.");
		return false;
	}

	char realpath[PLATFORM_MAX_PATH];
	if (!ResolveSafeGamePath(path, realpath, sizeof(realpath)))
	{
		smutils->LogError(myself, "Rejected unsafe file path: %s", path.c_str());
		return false;
	}

	if (isUpload)
	{
		file = fopen(realpath, "rb");
	}
	else
	{
		file = fopen(realpath, "wb");
	}
	if (file == nullptr)
	{
		smutils->LogError(myself, "Could not open file %s.", realpath);
		return false;
	}

	if (isUpload)
	{
#if defined _WIN32
		struct _stat64 fileStat;
		int statRes = _fstat64(_fileno(file), &fileStat);
#else
		struct stat fileStat;
		int statRes = fstat(fileno(file), &fileStat);
#endif
		if (statRes != 0 || (fileStat.st_mode & S_IFMT) != S_IFREG || fileStat.st_size < 0)
		{
			smutils->LogError(myself, "Upload path is not a valid regular file: %s", path.c_str());
			return false;
		}

		curl_easy_setopt(curl, CURLOPT_READDATA, file);
		curl_easy_setopt(curl, CURLOPT_READFUNCTION, fread);
		curl_easy_setopt(curl, CURLOPT_UPLOAD, 1L);
		curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, &IgnoreResponseBody);
		curl_easy_setopt(curl, CURLOPT_INFILESIZE_LARGE, static_cast<curl_off_t>(fileStat.st_size));
	}
	else
	{
		curl_easy_setopt(curl, CURLOPT_WRITEDATA, file);
		curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, fwrite);
	}

	if (g_CurlShare != nullptr)
	{
		curl_easy_setopt(curl, CURLOPT_SHARE, g_CurlShare);
	}

	curl_easy_setopt(curl, CURLOPT_DNS_CACHE_TIMEOUT, 300L);
	curl_easy_setopt(curl, CURLOPT_DNS_SHUFFLE_ADDRESSES, 1L);

	// Restrict protocols and redirects strictly to HTTP/HTTPS to prevent SSRF via file://, gopher://, etc.
	curl_easy_setopt(curl, CURLOPT_PROTOCOLS_STR, "http,https");
	curl_easy_setopt(curl, CURLOPT_REDIR_PROTOCOLS_STR, "http,https");

	// Only pass CURLOPT_CAINFO when the bundled CA file exists; otherwise fall back to OS CA store
	if (g_RipExt.hasCaBundle)
	{
		curl_easy_setopt(curl, CURLOPT_CAINFO, g_RipExt.caBundlePath);
	}

	// Enforce strict TLS certificate and hostname validation with best-effort revocation checks
	curl_easy_setopt(curl, CURLOPT_SSL_VERIFYPEER, 1L);
	curl_easy_setopt(curl, CURLOPT_SSL_VERIFYHOST, 2L);
	curl_easy_setopt(curl, CURLOPT_SSL_OPTIONS, CURLSSLOPT_REVOKE_BEST_EFFORT);

	// Enable transparent gzip/deflate/br decompression
	curl_easy_setopt(curl, CURLOPT_ACCEPT_ENCODING, "");

	curl_easy_setopt(curl, CURLOPT_BUFFERSIZE, 65536L);
	curl_easy_setopt(curl, CURLOPT_CONNECTTIMEOUT, connectTimeout);
	curl_easy_setopt(curl, CURLOPT_ERRORBUFFER, error);
	curl_easy_setopt(curl, CURLOPT_FOLLOWLOCATION, 1L);
	curl_easy_setopt(curl, CURLOPT_HTTPHEADER, headers);
	curl_easy_setopt(curl, CURLOPT_MAXREDIRS, maxRedirects);
	curl_easy_setopt(curl, CURLOPT_NOSIGNAL, 1L);
	curl_easy_setopt(curl, CURLOPT_PIPEWAIT, 1L);
	// Enable TCP keep-alive to detect dead connections cleanly
	curl_easy_setopt(curl, CURLOPT_TCP_KEEPALIVE, 1L);
	curl_easy_setopt(curl, CURLOPT_TCP_KEEPIDLE, 30L);
	curl_easy_setopt(curl, CURLOPT_TCP_KEEPINTVL, 15L);
	curl_easy_setopt(curl, CURLOPT_PRIVATE, this);
	curl_easy_setopt(curl, CURLOPT_TIMEOUT, timeout);
	curl_easy_setopt(curl, CURLOPT_URL, url.c_str());
	curl_easy_setopt(curl, CURLOPT_USERAGENT, SM_RIPEXT_USER_AGENT);

	if (maxRecvSpeed > 0)
	{
		curl_easy_setopt(curl, CURLOPT_MAX_RECV_SPEED_LARGE, static_cast<curl_off_t>(maxRecvSpeed));
	}
	if (maxSendSpeed > 0)
	{
		curl_easy_setopt(curl, CURLOPT_MAX_SEND_SPEED_LARGE, static_cast<curl_off_t>(maxSendSpeed));
	}
	if (useBasicAuth)
	{
		// Do not forward Basic Auth credentials to third-party hosts on HTTP redirects
		curl_easy_setopt(curl, CURLOPT_UNRESTRICTED_AUTH, 0L);
		curl_easy_setopt(curl, CURLOPT_HTTPAUTH, CURLAUTH_BASIC);
		curl_easy_setopt(curl, CURLOPT_USERNAME, username.c_str());
		curl_easy_setopt(curl, CURLOPT_PASSWORD, password.c_str());
	}

	return true;
}

void HTTPFileContext::OnCompleted()
{
	// Flush and close the file handle before notifying SourcePawn plugins so the file is unlocked on disk
	if (file != nullptr)
	{
		fclose(file);
		file = nullptr;
	}

	/* Return early if the plugin was unloaded while the thread was running */
	if (forward->GetFunctionCount() == 0)
	{
		return;
	}

	long status;
	curl_easy_getinfo(curl, CURLINFO_RESPONSE_CODE, &status);

	forward->PushCell(status);
	forward->PushCell(value);
	forward->PushString(error);
	forward->Execute(nullptr);
}

off_t FileSize(FILE *fd)
{
#ifdef WIN32
	struct _stat file_info;
	int stat_res = _fstat(fileno(fd), &file_info);
#else
	struct stat file_info;
	int stat_res = fstat(fileno(fd), &file_info);
#endif // WIN32

	if (stat_res != 0)
	{
		return -1;
	}

	return file_info.st_size;
}
