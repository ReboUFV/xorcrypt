#include <stdio.h>
#include <string.h>
#include "../include/xorcrypt.h" 

static void xorcrypt_logic(const uint8_t *input, uint8_t *output, size_t len, const uint8_t *key, size_t key_len)
{
	if (len == 0 || key_len == 0 || input == NULL || output == NULL || key == NULL) 
	{
        return; 
    }

	for (size_t i = 0; i < len; i++)
	{
		output[i] = input[i] ^ key[i % key_len];
	}
}

void xorcrypt_encrypt(const uint8_t* input, uint8_t* output, size_t len, const uint8_t* key, size_t key_len)
{
	xorcrypt_logic(input, output, len, key, key_len);
}

void xorcrypt_decrypt(const uint8_t* input, uint8_t* output, size_t len, const uint8_t* key, size_t key_len)
{
	xorcrypt_logic(input, output, len, key, key_len);
}

void xorcrypt_hex_dump(const uint8_t* data, size_t len)
{
	if (!data)
	{
		return;
	}
	for (size_t i = 0; i < len; i++)
	{
		printf("%02X ", data[i]);
	}
	printf("\n");
}

void xorcrypt_str_dump(const uint8_t* data, size_t len)
{
	if (!data)
	{
		return;
	}
	printf("|");
	for (size_t i = 0; i < len; i++)
	{
		// Checks if is ASCII 
		if (data[i] >= 32 && data[i] <= 126)
		{
			printf("%c", data[i]);
		}
		else
		{
			printf(".");
		}
	}
	printf("|\n");
}

void xorcrypt_wipe(uint8_t* buffer, size_t len)
{
	if (!buffer)
	{
		return;
	}

	for (size_t i = 0; i < len; i++)
	{
		buffer[i] = 0;
	}
}
