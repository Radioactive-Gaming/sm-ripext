cmake_minimum_required(VERSION 3.16)
project(sm-ripext C CXX)

# Match SourceMod 1.12 and Metamod:Source 1.12 C++17 language standard
set(CMAKE_C_STANDARD 17)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_POSITION_INDEPENDENT_CODE ON)

# Hide all symbols by default across static libraries and extension targets to prevent
# runtime dynamic linker collisions with SourceMod, Metamod, or other extensions
set(CMAKE_C_VISIBILITY_PRESET hidden)
set(CMAKE_CXX_VISIBILITY_PRESET hidden)
set(CMAKE_VISIBILITY_INLINES_HIDDEN ON)

# Paths to SourceMod and Metamod:Source (override via -DSM_ROOT=... -DMMS_ROOT=...)
set(SM_ROOT "${CMAKE_CURRENT_SOURCE_DIR}/../sourcemod" CACHE PATH "Path to SourceMod source tree")
set(MMS_ROOT "${CMAKE_CURRENT_SOURCE_DIR}/../metamod-source" CACHE PATH "Path to Metamod:Source tree")

# ------------------------------------------------------------------------------
# 1. zlib (1.4)
# ------------------------------------------------------------------------------
add_library(rip_zlib STATIC
  zlib/adler32.c
  zlib/compress.c
  zlib/crc32.c
  zlib/deflate.c
  zlib/gzclose.c
  zlib/gzlib.c
  zlib/gzread.c
  zlib/gzwrite.c
  zlib/infback.c
  zlib/inffast.c
  zlib/inflate.c
  zlib/inftrees.c
  zlib/trees.c
  zlib/uncompr.c
  zlib/zutil.c
)
target_include_directories(rip_zlib PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}/zlib")
if(UNIX)
  target_compile_definitions(rip_zlib PRIVATE HAVE_UNISTD_H)
endif()

# ------------------------------------------------------------------------------
# 2. Jansson (2.15.1)
# ------------------------------------------------------------------------------
add_library(rip_jansson STATIC
  jansson/src/dump.c
  jansson/src/error.c
  jansson/src/hashtable.c
  jansson/src/hashtable_seed.c
  jansson/src/load.c
  jansson/src/memory.c
  jansson/src/pack_unpack.c
  jansson/src/strbuffer.c
  jansson/src/strconv.c
  jansson/src/utf.c
  jansson/src/value.c
)
target_include_directories(rip_jansson
  PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}/jansson/include"
  PRIVATE
    "${CMAKE_CURRENT_SOURCE_DIR}/jansson/private_include"
    "${CMAKE_CURRENT_SOURCE_DIR}/jansson/src"
)
target_compile_definitions(rip_jansson PRIVATE HAVE_CONFIG_H)

# ------------------------------------------------------------------------------
# 3. nghttp2 (1.71.0)
# ------------------------------------------------------------------------------
add_library(rip_nghttp2 STATIC
  nghttp2/lib/nghttp2_pq.c
  nghttp2/lib/nghttp2_map.c
  nghttp2/lib/nghttp2_queue.c
  nghttp2/lib/nghttp2_frame.c
  nghttp2/lib/nghttp2_buf.c
  nghttp2/lib/nghttp2_stream.c
  nghttp2/lib/nghttp2_outbound_item.c
  nghttp2/lib/nghttp2_session.c
  nghttp2/lib/nghttp2_submit.c
  nghttp2/lib/nghttp2_helper.c
  nghttp2/lib/nghttp2_alpn.c
  nghttp2/lib/nghttp2_hd.c
  nghttp2/lib/nghttp2_hd_huffman.c
  nghttp2/lib/nghttp2_hd_huffman_data.c
  nghttp2/lib/nghttp2_version.c
  nghttp2/lib/nghttp2_priority_spec.c
  nghttp2/lib/nghttp2_option.c
  nghttp2/lib/nghttp2_callbacks.c
  nghttp2/lib/nghttp2_mem.c
  nghttp2/lib/nghttp2_http.c
  nghttp2/lib/nghttp2_rcbuf.c
  nghttp2/lib/nghttp2_extpri.c
  nghttp2/lib/nghttp2_ratelim.c
  nghttp2/lib/nghttp2_time.c
  nghttp2/lib/nghttp2_debug.c
  nghttp2/lib/sfparse.c
)
target_include_directories(rip_nghttp2
  PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}/nghttp2/lib/includes"
  PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/nghttp2/lib"
)
target_compile_definitions(rip_nghttp2
  PUBLIC NGHTTP2_STATICLIB
  PRIVATE BUILDING_NGHTTP2
)
if(UNIX AND NOT APPLE)
  target_compile_definitions(rip_nghttp2 PRIVATE HAVE_NETINET_IN_H)
elseif(WIN32)
  target_compile_definitions(rip_nghttp2 PRIVATE ssize_t=int)
endif()

# ------------------------------------------------------------------------------
# 4. libuv (1.53.0)
# ------------------------------------------------------------------------------
set(LIBUV_SOURCES
  libuv/src/fs-poll.c
  libuv/src/idna.c
  libuv/src/inet.c
  libuv/src/random.c
  libuv/src/strscpy.c
  libuv/src/strtok.c
  libuv/src/thread-common.c
  libuv/src/threadpool.c
  libuv/src/timer.c
  libuv/src/uv-common.c
  libuv/src/uv-data-getter-setters.c
  libuv/src/version.c
)

if(WIN32)
  list(APPEND LIBUV_SOURCES
    libuv/src/win/async.c
    libuv/src/win/core.c
    libuv/src/win/detect-wakeup.c
    libuv/src/win/dl.c
    libuv/src/win/error.c
    libuv/src/win/fs.c
    libuv/src/win/fs-event.c
    libuv/src/win/getaddrinfo.c
    libuv/src/win/getnameinfo.c
    libuv/src/win/handle.c
    libuv/src/win/loop-watcher.c
    libuv/src/win/pipe.c
    libuv/src/win/thread.c
    libuv/src/win/poll.c
    libuv/src/win/process.c
    libuv/src/win/process-stdio.c
    libuv/src/win/signal.c
    libuv/src/win/snprintf.c
    libuv/src/win/stream.c
    libuv/src/win/tcp.c
    libuv/src/win/tty.c
    libuv/src/win/udp.c
    libuv/src/win/util.c
    libuv/src/win/winapi.c
    libuv/src/win/winsock.c
  )
else()
  list(APPEND LIBUV_SOURCES
    libuv/src/unix/async.c
    libuv/src/unix/core.c
    libuv/src/unix/dl.c
    libuv/src/unix/fs.c
    libuv/src/unix/getaddrinfo.c
    libuv/src/unix/getnameinfo.c
    libuv/src/unix/loop-watcher.c
    libuv/src/unix/loop.c
    libuv/src/unix/pipe.c
    libuv/src/unix/poll.c
    libuv/src/unix/process.c
    libuv/src/unix/random-devurandom.c
    libuv/src/unix/signal.c
    libuv/src/unix/stream.c
    libuv/src/unix/tcp.c
    libuv/src/unix/thread.c
    libuv/src/unix/tty.c
    libuv/src/unix/udp.c
    libuv/src/unix/proctitle.c
  )
  if(APPLE)
    list(APPEND LIBUV_SOURCES
      libuv/src/unix/bsd-ifaddrs.c
      libuv/src/unix/kqueue.c
      libuv/src/unix/random-getentropy.c
      libuv/src/unix/darwin-proctitle.c
      libuv/src/unix/darwin.c
      libuv/src/unix/fsevents.c
    )
  else()
    list(APPEND LIBUV_SOURCES
      libuv/src/unix/linux.c
      libuv/src/unix/procfs-exepath.c
      libuv/src/unix/random-getrandom.c
      libuv/src/unix/random-sysctl-linux.c
    )
  endif()
endif()

add_library(rip_uv STATIC ${LIBUV_SOURCES})
target_include_directories(rip_uv
  PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}/libuv/include"
  PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/libuv/src"
)
if(UNIX AND NOT APPLE)
  target_compile_definitions(rip_uv PRIVATE _GNU_SOURCE _POSIX_C_SOURCE=200112)
endif()

# ------------------------------------------------------------------------------
# 5. Mbed TLS (3.6.8 LTS)
# ------------------------------------------------------------------------------
add_library(rip_mbedtls STATIC
  # src_crypto
  mbedtls/library/aes.c
  mbedtls/library/aesni.c
  mbedtls/library/aesce.c
  mbedtls/library/aria.c
  mbedtls/library/asn1parse.c
  mbedtls/library/asn1write.c
  mbedtls/library/base64.c
  mbedtls/library/bignum.c
  mbedtls/library/bignum_core.c
  mbedtls/library/bignum_mod.c
  mbedtls/library/bignum_mod_raw.c
  mbedtls/library/block_cipher.c
  mbedtls/library/camellia.c
  mbedtls/library/ccm.c
  mbedtls/library/chacha20.c
  mbedtls/library/chachapoly.c
  mbedtls/library/cipher.c
  mbedtls/library/cipher_wrap.c
  mbedtls/library/constant_time.c
  mbedtls/library/cmac.c
  mbedtls/library/ctr_drbg.c
  mbedtls/library/des.c
  mbedtls/library/dhm.c
  mbedtls/library/ecdh.c
  mbedtls/library/ecdsa.c
  mbedtls/library/ecjpake.c
  mbedtls/library/ecp.c
  mbedtls/library/ecp_curves.c
  mbedtls/library/entropy.c
  mbedtls/library/entropy_poll.c
  mbedtls/library/error.c
  mbedtls/library/gcm.c
  mbedtls/library/hkdf.c
  mbedtls/library/hmac_drbg.c
  mbedtls/library/lmots.c
  mbedtls/library/lms.c
  mbedtls/library/md.c
  mbedtls/library/md5.c
  mbedtls/library/memory_buffer_alloc.c
  mbedtls/library/nist_kw.c
  mbedtls/library/oid.c
  mbedtls/library/padlock.c
  mbedtls/library/pem.c
  mbedtls/library/pk.c
  mbedtls/library/pk_ecc.c
  mbedtls/library/pk_wrap.c
  mbedtls/library/pkcs12.c
  mbedtls/library/pkcs5.c
  mbedtls/library/pkparse.c
  mbedtls/library/pkwrite.c
  mbedtls/library/platform.c
  mbedtls/library/platform_util.c
  mbedtls/library/poly1305.c
  mbedtls/library/psa_crypto.c
  mbedtls/library/psa_crypto_aead.c
  mbedtls/library/psa_crypto_cipher.c
  mbedtls/library/psa_crypto_client.c
  mbedtls/library/psa_crypto_driver_wrappers_no_static.c
  mbedtls/library/psa_crypto_ecp.c
  mbedtls/library/psa_crypto_ffdh.c
  mbedtls/library/psa_crypto_hash.c
  mbedtls/library/psa_crypto_mac.c
  mbedtls/library/psa_crypto_pake.c
  mbedtls/library/psa_crypto_rsa.c
  mbedtls/library/psa_crypto_random.c
  mbedtls/library/psa_crypto_se.c
  mbedtls/library/psa_crypto_slot_management.c
  mbedtls/library/psa_crypto_storage.c
  mbedtls/library/psa_its_file.c
  mbedtls/library/psa_util.c
  mbedtls/library/ripemd160.c
  mbedtls/library/rsa.c
  mbedtls/library/rsa_alt_helpers.c
  mbedtls/library/sha1.c
  mbedtls/library/sha256.c
  mbedtls/library/sha512.c
  mbedtls/library/sha3.c
  mbedtls/library/threading.c
  mbedtls/library/timing.c
  mbedtls/library/version.c
  mbedtls/library/version_features.c
  # src_x509
  mbedtls/library/pkcs7.c
  mbedtls/library/x509.c
  mbedtls/library/x509_create.c
  mbedtls/library/x509_crl.c
  mbedtls/library/x509_crt.c
  mbedtls/library/x509_csr.c
  mbedtls/library/x509write.c
  mbedtls/library/x509write_crt.c
  mbedtls/library/x509write_csr.c
  # src_tls
  mbedtls/library/debug.c
  mbedtls/library/mps_reader.c
  mbedtls/library/mps_trace.c
  mbedtls/library/net_sockets.c
  mbedtls/library/ssl_cache.c
  mbedtls/library/ssl_ciphersuites.c
  mbedtls/library/ssl_client.c
  mbedtls/library/ssl_cookie.c
  mbedtls/library/ssl_debug_helpers_generated.c
  mbedtls/library/ssl_msg.c
  mbedtls/library/ssl_ticket.c
  mbedtls/library/ssl_tls.c
  mbedtls/library/ssl_tls12_client.c
  mbedtls/library/ssl_tls12_server.c
  mbedtls/library/ssl_tls13_keys.c
  mbedtls/library/ssl_tls13_server.c
  mbedtls/library/ssl_tls13_client.c
  mbedtls/library/ssl_tls13_generic.c
)
target_include_directories(rip_mbedtls
  PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}/mbedtls/include"
  PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/mbedtls/library"
)
set_target_properties(rip_mbedtls PROPERTIES C_STANDARD 11)

# ------------------------------------------------------------------------------
# 6. libcurl (8.24.0)
# ------------------------------------------------------------------------------
add_library(rip_curl STATIC
  # LIB_CURLX_CFILES
  curl/lib/curlx/base64.c
  curl/lib/curlx/basename.c
  curl/lib/curlx/dynbuf.c
  curl/lib/curlx/win32-fopen.c
  curl/lib/curlx/inet_ntop.c
  curl/lib/curlx/inet_pton.c
  curl/lib/curlx/multibyte.c
  curl/lib/curlx/nonblock.c
  curl/lib/curlx/snprintf.c
  curl/lib/curlx/strcopy.c
  curl/lib/curlx/strdup.c
  curl/lib/curlx/strerr.c
  curl/lib/curlx/strparse.c
  curl/lib/curlx/timediff.c
  curl/lib/curlx/timeval.c
  curl/lib/curlx/version_win32.c
  curl/lib/curlx/wait.c
  curl/lib/curlx/warnless.c
  curl/lib/curlx/winapi.c

  # LIB_VAUTH_CFILES

  curl/lib/vauth/cleartext.c
  curl/lib/vauth/cram.c
  curl/lib/vauth/digest.c
  curl/lib/vauth/digest_sspi.c
  curl/lib/vauth/gsasl.c
  curl/lib/vauth/krb5_gssapi.c
  curl/lib/vauth/krb5_sspi.c
  curl/lib/vauth/oauth2.c
  curl/lib/vauth/spnego_gssapi.c
  curl/lib/vauth/spnego_sspi.c
  curl/lib/vauth/vauth.c

  # LIB_VDNS_CFILES

  curl/lib/vdns/asyn-ares.c
  curl/lib/vdns/asyn-base.c
  curl/lib/vdns/asyn-thrdd.c
  curl/lib/vdns/cf-dns.c
  curl/lib/vdns/dnscache.c
  curl/lib/vdns/doh.c
  curl/lib/vdns/hostip.c
  curl/lib/vdns/hostip4.c
  curl/lib/vdns/hostip6.c
  curl/lib/vdns/httpsrr.c

  # LIB_VTLS_CFILES

  curl/lib/vtls/apple.c
  curl/lib/vtls/cipher_suite.c
  curl/lib/vtls/gtls.c
  curl/lib/vtls/hostcheck.c
  curl/lib/vtls/keylog.c
  curl/lib/vtls/mbedtls.c
  curl/lib/vtls/openssl.c
  curl/lib/vtls/rustls.c
  curl/lib/vtls/schannel.c
  curl/lib/vtls/schannel_verify.c
  curl/lib/vtls/vtls.c
  curl/lib/vtls/vtls_config.c
  curl/lib/vtls/vtls_scache.c
  curl/lib/vtls/vtls_spack.c
  curl/lib/vtls/wolfssl.c
  curl/lib/vtls/x509asn1.c

  # LIB_VQUIC_CFILES

  curl/lib/vquic/capsule.c
  curl/lib/vquic/cf-capsule.c
  curl/lib/vquic/cf-ngtcp2.c
  curl/lib/vquic/cf-ngtcp2-cmn.c
  curl/lib/vquic/cf-ngtcp2-proxy.c
  curl/lib/vquic/cf-quiche.c
  curl/lib/vquic/ngtcp2_shim.c
  curl/lib/vquic/vquic.c
  curl/lib/vquic/vquic-tls.c

  # LIB_VSSH_CFILES

  curl/lib/vssh/libssh.c
  curl/lib/vssh/libssh2.c
  curl/lib/vssh/vssh.c

  # LIB_CFILES

  curl/lib/altsvc.c
  curl/lib/amigaos.c
  curl/lib/api.c
  curl/lib/bufq.c
  curl/lib/bufref.c
  curl/lib/cf-h1-proxy.c
  curl/lib/cf-h2-proxy.c
  curl/lib/cf-haproxy.c
  curl/lib/cf-https-connect.c
  curl/lib/cf-ip-happy.c
  curl/lib/cf-recvbuf.c
  curl/lib/cf-setup.c
  curl/lib/cf-socket.c
  curl/lib/cfilters.c
  curl/lib/conncache.c
  curl/lib/connect.c
  curl/lib/content_encoding.c
  curl/lib/cookie.c
  curl/lib/creds.c
  curl/lib/cshutdn.c
  curl/lib/curl_addrinfo.c
  curl/lib/curl_fnmatch.c
  curl/lib/curl_fopen.c
  curl/lib/curl_get_line.c
  curl/lib/curl_gethostname.c
  curl/lib/curl_gssapi.c
  curl/lib/curl_memrchr.c
  curl/lib/curl_range.c
  curl/lib/curl_refcount.c
  curl/lib/curl_sasl.c
  curl/lib/curl_sha512_256.c
  curl/lib/curl_share.c
  curl/lib/curl_sspi.c
  curl/lib/curl_threads.c
  curl/lib/curl_trc.c
  curl/lib/cw-out.c
  curl/lib/cw-pause.c
  curl/lib/dict.c
  curl/lib/dynhds.c
  curl/lib/easy.c
  curl/lib/easygetopt.c
  curl/lib/easyoptions.c
  curl/lib/escape.c
  curl/lib/fake_addrinfo.c
  curl/lib/file.c
  curl/lib/fileinfo.c
  curl/lib/formdata.c
  curl/lib/frzn_strs.c
  curl/lib/ftp.c
  curl/lib/ftplistparser.c
  curl/lib/getenv.c
  curl/lib/getinfo.c
  curl/lib/gopher.c
  curl/lib/hash.c
  curl/lib/headers.c
  curl/lib/hmac.c
  curl/lib/hsts.c
  curl/lib/http.c
  curl/lib/http1.c
  curl/lib/http2.c
  curl/lib/http_aws_sigv4.c
  curl/lib/http_httpsig.c
  curl/lib/curl_ed25519.c
  curl/lib/http_chunks.c
  curl/lib/http_digest.c
  curl/lib/http_negotiate.c
  curl/lib/http_proxy.c
  curl/lib/idn.c
  curl/lib/if2ip.c
  curl/lib/imap.c
  curl/lib/ldap.c
  curl/lib/llist.c
  curl/lib/macos.c
  curl/lib/md5.c
  curl/lib/memdebug.c
  curl/lib/mime.c
  curl/lib/mprintf.c
  curl/lib/mqtt.c
  curl/lib/multi.c
  curl/lib/multi_ev.c
  curl/lib/multi_ntfy.c
  curl/lib/netrc.c
  curl/lib/ngh2_shim.c
  curl/lib/openldap.c
  curl/lib/parsedate.c
  curl/lib/peer.c
  curl/lib/pingpong.c
  curl/lib/pop3.c
  curl/lib/progress.c
  curl/lib/protocol.c
  curl/lib/proxy.c
  curl/lib/psl.c
  curl/lib/ptrarray.c
  curl/lib/rand.c
  curl/lib/ratelimit.c
  curl/lib/request.c
  curl/lib/rtsp.c
  curl/lib/select.c
  curl/lib/sendf.c
  curl/lib/setopt.c
  curl/lib/sha256.c
  curl/lib/slist.c
  curl/lib/smtp.c
  curl/lib/socketpair.c
  curl/lib/socks.c
  curl/lib/socks_gssapi.c
  curl/lib/socks_sspi.c
  curl/lib/splay.c
  curl/lib/strcase.c
  curl/lib/strequal.c
  curl/lib/strerror.c
  curl/lib/telnet.c
  curl/lib/tftp.c
  curl/lib/thrdpool.c
  curl/lib/thrdqueue.c
  curl/lib/transfer.c
  curl/lib/u8_strset.c
  curl/lib/u32_ptrset.c
  curl/lib/uint-bset.c
  curl/lib/uint-spbset.c
  curl/lib/uint-table.c
  curl/lib/url.c
  curl/lib/urlapi.c
  curl/lib/version.c
  curl/lib/ws.c
)
target_include_directories(rip_curl
  PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}/curl/include"
  PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/curl/lib"
)
target_compile_definitions(rip_curl
  PUBLIC CURL_STATICLIB
  PRIVATE BUILDING_LIBCURL HAVE_CONFIG_H HTTP_ONLY
)
if(UNIX AND NOT APPLE)
  target_compile_definitions(rip_curl PRIVATE _GNU_SOURCE)
endif()
target_link_libraries(rip_curl PRIVATE rip_mbedtls rip_nghttp2 rip_zlib)

# ------------------------------------------------------------------------------
# 7. rip.ext (SourceMod Extension)
# ------------------------------------------------------------------------------
add_library(rip.ext SHARED
  extension.cpp
  httpclient.cpp
  httprequest.cpp
  httprequestcontext.cpp
  httpfilecontext.cpp
  httpformcontext.cpp
  http_natives.cpp
  json_natives.cpp
  "${SM_ROOT}/public/smsdk_ext.cpp"
)
set_target_properties(rip.ext PROPERTIES PREFIX "")

target_include_directories(rip.ext PRIVATE
  "${CMAKE_CURRENT_SOURCE_DIR}"
  "${SM_ROOT}/public"
  "${SM_ROOT}/public/extensions"
  "${SM_ROOT}/sourcepawn/include"
  "${SM_ROOT}/public/amtl/amtl"
  "${SM_ROOT}/public/amtl"
  "${MMS_ROOT}/core"
  "${MMS_ROOT}/core/sourcehook"
)

if(UNIX)
  target_compile_definitions(rip.ext PRIVATE
    stricmp=strcasecmp
    _stricmp=strcasecmp
    _snprintf=snprintf
    _vsnprintf=vsnprintf
    HAVE_STDINT_H
    GNUC
    POSIX
  )
  if(NOT APPLE)
    target_compile_definitions(rip.ext PRIVATE _LINUX)
  endif()
  target_compile_options(rip.ext PRIVATE
    -fno-rtti
    -fno-exceptions
    -Wno-mismatched-new-delete
  )
elseif(WIN32)
  target_compile_options(rip.ext PRIVATE /GR-)
endif()

target_link_libraries(rip.ext PRIVATE
  rip_curl
  rip_jansson
  rip_mbedtls
  rip_nghttp2
  rip_uv
  rip_zlib
)

if(UNIX AND NOT APPLE)
  target_link_libraries(rip.ext PRIVATE rt pthread dl)
  # Strip global symbol exports from all statically linked archives (libcurl, mbedtls, libuv, nghttp2, jansson, zlib)
  target_link_options(rip.ext PRIVATE "-Wl,--exclude-libs,ALL")
elseif(APPLE)
  target_link_libraries(rip.ext PRIVATE "-framework CoreFoundation" "-framework SystemConfiguration")
elseif(WIN32)
  target_link_libraries(rip.ext PRIVATE bcrypt dbghelp iphlpapi psapi synchronization userenv ws2_32)
endif()
