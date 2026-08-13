#ifndef SOCKET_COMMON_H
#define SOCKET_COMMON_H
#ifdef _WIN32
    #define _WIN32_WINNT 0x0601
    #include <winsock2.h>
    #include <ws2tcpip.h>
    #pragma comment(lib, "ws2_32.lib")
    typedef SOCKET SocketType;
    #define CLOSE_SOCKET(s) closesocket(s)
    #define INVALID_SOCKET_VAL INVALID_SOCKET
    #define SOCKET_ERR_VAL SOCKET_ERROR
#else
    #include <sys/socket.h>
    #include <arpa/inet.h>
    #include <unistd.h>
    #include <netinet/in.h>
    typedef int SocketType;
    #define CLOSE_SOCKET(s) close(s)
    #define INVALID_SOCKET_VAL -1
    #define SOCKET_ERR_VAL -1
#endif

#include <iostream>
#include <cstring>
#include <vector>
#include <string>
#include <cstdint>
#include <cerrno>
#ifndef NO_OPENSSL
#include <openssl/evp.h>
#include <openssl/err.h>

static const unsigned char kAesKey[32] = {
    'n','y','a','n','g','_','s','h','a','r','e','d','_','s','e','c',
    'r','e','t','_','k','e','y','_','3','2','b','y','t','e','s','!'
};
static const unsigned char kAesIv[16] = {
    'n','y','a','n','g','_','i','n','i','t','_','v','e','c','t','r'
};

inline bool xor_transform(std::string& data, const std::string& key) {
    if (key.empty()) return false;
    for (size_t i = 0; i < data.size(); ++i) {
        data[i] ^= key[i % key.size()];
    }
    return true;
}

inline bool aes_encrypt(const std::string& plaintext, std::string& ciphertext) {
    EVP_CIPHER_CTX* ctx = EVP_CIPHER_CTX_new();
    if (!ctx) return false;

    if (EVP_EncryptInit_ex(ctx, EVP_aes_256_cbc(), nullptr, kAesKey, kAesIv) != 1) {
        EVP_CIPHER_CTX_free(ctx);
        return false;
    }

    ciphertext.resize(plaintext.size() + EVP_CIPHER_block_size(EVP_aes_256_cbc()));
    int out_len = 0;
    if (EVP_EncryptUpdate(ctx,
                          reinterpret_cast<unsigned char*>(&ciphertext[0]),
                          &out_len,
                          reinterpret_cast<const unsigned char*>(plaintext.data()),
                          static_cast<int>(plaintext.size())) != 1) {
        EVP_CIPHER_CTX_free(ctx);
        return false;
    }
    int total_len = out_len;

    if (EVP_EncryptFinal_ex(ctx,
                             reinterpret_cast<unsigned char*>(&ciphertext[0]) + out_len,
                             &out_len) != 1) {
        EVP_CIPHER_CTX_free(ctx);
        return false;
    }
    total_len += out_len;
    ciphertext.resize(total_len);
    EVP_CIPHER_CTX_free(ctx);
    return true;
}

inline bool aes_decrypt(const std::string& ciphertext, std::string& plaintext) {
    EVP_CIPHER_CTX* ctx = EVP_CIPHER_CTX_new();
    if (!ctx) return false;

    if (EVP_DecryptInit_ex(ctx, EVP_aes_256_cbc(), nullptr, kAesKey, kAesIv) != 1) {
        EVP_CIPHER_CTX_free(ctx);
        return false;
    }

    plaintext.resize(ciphertext.size());
    int out_len = 0;
    if (EVP_DecryptUpdate(ctx,
                          reinterpret_cast<unsigned char*>(&plaintext[0]),
                          &out_len,
                          reinterpret_cast<const unsigned char*>(ciphertext.data()),
                          static_cast<int>(ciphertext.size())) != 1) {
        EVP_CIPHER_CTX_free(ctx);
        return false;
    }
    int total_len = out_len;

    if (EVP_DecryptFinal_ex(ctx,
                             reinterpret_cast<unsigned char*>(&plaintext[0]) + out_len,
                             &out_len) != 1) {
        EVP_CIPHER_CTX_free(ctx);
        return false;
    }
    total_len += out_len;
    plaintext.resize(total_len);
    EVP_CIPHER_CTX_free(ctx);
    return true;
}

inline bool encrypt_payload(const std::string& plaintext, std::string& ciphertext) {
    return aes_encrypt(plaintext, ciphertext);
}

inline bool decrypt_payload(const std::string& ciphertext, std::string& plaintext) {
    return aes_decrypt(ciphertext, plaintext);
}
#else
inline bool xor_transform(std::string& data, const std::string& key) {
    if (key.empty()) return false;
    for (size_t i = 0; i < data.size(); ++i) {
        data[i] ^= key[i % key.size()];
    }
    return true;
}

inline bool encrypt_payload(const std::string& plaintext, std::string& ciphertext) {
    ciphertext = plaintext;
    xor_transform(ciphertext, "nyang_fallback_key");
    return true;
}

inline bool decrypt_payload(const std::string& ciphertext, std::string& plaintext) {
    plaintext = ciphertext;
    xor_transform(plaintext, "nyang_fallback_key");
    return true;
}
#endif

inline bool init_networking() {
#ifdef _WIN32
    WSADATA wsaData;
    return WSAStartup(MAKEWORD(2, 2), &wsaData) == 0;
#endif
    return true;
}

inline void cleanup_networking() {
#ifdef _WIN32
    WSACleanup();
#endif
}

inline bool set_socket_recv_timeout(SocketType sock, int seconds) {
#ifdef _WIN32
    DWORD timeout_ms = static_cast<DWORD>(seconds * 1000);
    return setsockopt(sock, SOL_SOCKET, SO_RCVTIMEO, reinterpret_cast<const char*>(&timeout_ms), sizeof(timeout_ms)) == 0;
#else
    timeval timeout{seconds, 0};
    return setsockopt(sock, SOL_SOCKET, SO_RCVTIMEO, &timeout, sizeof(timeout)) == 0;
#endif
}

enum class PacketType : uint8_t {
    PING = 0,
    SHELL_CMD = 1,
    SHELL_RESULT = 2,
    DISCONNECT = 3,
    SYSTEM_INFO = 4,
    HEARTBEAT = 5,
    HEARTBEAT_ACK = 6,
    FILE_UPLOAD = 7,
    FILE_DOWNLOAD = 8,
    FILE_DATA = 9,
    FILE_STATUS = 10,
    SCREENSHOT = 11,
    KEYLOG_START = 12,
    KEYLOG_STOP = 13,
    KEYLOG_DATA = 14,
    KEYLOG_VIEW = 15
};

enum class RecvStatus {
    SUCCESS,
    TIMEOUT,
    DISCONNECTED
};

#pragma pack(push, 1)
struct PacketHeader {
    PacketType type;
    uint32_t length;
};
#pragma pack(pop)

inline bool send_all(SocketType sock, const char* data, size_t size) {
    size_t total_sent = 0;
    while (total_sent < size) {
        int sent = send(sock, data + total_sent, static_cast<int>(size - total_sent), 0);
        if (sent <= 0) return false;
        total_sent += static_cast<size_t>(sent);
    }
    return true;
}

inline RecvStatus recv_exact(SocketType sock, char* data, size_t size) {
    if (size == 0) return RecvStatus::SUCCESS;
    size_t total_recv = 0;
    while (total_recv < size) {
        int received = recv(sock, data + total_recv, static_cast<int>(size - total_recv), 0);
        if (received == 0) return RecvStatus::DISCONNECTED;
        if (received < 0) {
#ifdef _WIN32
            int err = WSAGetLastError();
            if (err == WSAETIMEDOUT || err == WSAEWOULDBLOCK) return RecvStatus::TIMEOUT;
#else
            int err = errno;
            if (err == EAGAIN || err == EWOULDBLOCK || err == ETIMEDOUT) return RecvStatus::TIMEOUT;
#endif
            return RecvStatus::DISCONNECTED;
        }
        total_recv += static_cast<size_t>(received);
    }
    return RecvStatus::SUCCESS;
}

inline bool send_packet(SocketType sock, PacketType type, const std::string& payload) {
    std::string encrypted_payload;
    if (!payload.empty()) {
        if (!encrypt_payload(payload, encrypted_payload)) return false;
    }

    PacketHeader header{type, static_cast<uint32_t>(encrypted_payload.size())};
    if (!send_all(sock, reinterpret_cast<const char*>(&header), sizeof(header))) return false;
    if (encrypted_payload.empty()) return true;
    return send_all(sock, encrypted_payload.data(), encrypted_payload.size());
}

inline RecvStatus recv_packet(SocketType sock, PacketHeader* header, std::string& payload) {
    payload.clear();
    set_socket_recv_timeout(sock, 3);
    
    RecvStatus status = recv_exact(sock, reinterpret_cast<char*>(header), sizeof(PacketHeader));
    if (status != RecvStatus::SUCCESS) return status;
    if (header->length > 1024 * 1024 * 16) return RecvStatus::DISCONNECTED;
    if (header->length == 0) return RecvStatus::SUCCESS;

    std::string encrypted_payload;
    encrypted_payload.resize(header->length);
    RecvStatus payload_status = recv_exact(sock, encrypted_payload.data(), header->length);
    if (payload_status != RecvStatus::SUCCESS) return payload_status;

    if (!decrypt_payload(encrypted_payload, payload)) return RecvStatus::DISCONNECTED;
    return RecvStatus::SUCCESS;
}

#endif