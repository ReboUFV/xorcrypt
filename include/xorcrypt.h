#ifndef XORCRYPT_H
#define XORCRYPT_H

#include <stdint.h>
#include <stddef.h>

/* --- Core API --- */
void xorcrypt_encrypt(const uint8_t* input, uint8_t* output, size_t len, const uint8_t* key, size_t key_len);
void xorcrypt_decrypt(const uint8_t* input, uint8_t* output, size_t len, const uint8_t* key, size_t key_len);

/* --- Utilities --- */
void xorcrypt_hex_dump(const uint8_t* data, size_t len);
void xorcrypt_str_dump(const uint8_t* data, size_t len);

/* --- Security --- */
void xorcrypt_wipe(uint8_t* buffer, size_t len);

#endif
