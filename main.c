#include <stdio.h>    
#include <stdlib.h>   
#include <string.h>  
#include "include/xorcrypt.h"

int main(int argc, char* argv[])
{
	if (argc != 2)
	{
		printf("Wrong argument count");
		return -1;
	}
	printf("%s\n", argv[1]);
	
	char *key = "WTF";
	size_t key_len = strlen(key);
	size_t cypher_len = strlen(argv[1]);

	uint8_t	*secret;
	secret = (uint8_t*)malloc(cypher_len);
	uint8_t *reveal;
	reveal = (uint8_t*)malloc(cypher_len);

	xorcrypt_encrypt((const uint8_t*)argv[1], secret, cypher_len, (const uint8_t*)key, key_len);
	xorcrypt_hex_dump(secret, cypher_len);
	xorcrypt_str_dump(secret, cypher_len);
	
	xorcrypt_decrypt(secret, reveal, cypher_len, (const uint8_t*)key, key_len);
	xorcrypt_hex_dump(reveal, cypher_len);
	xorcrypt_str_dump(reveal, cypher_len);

	xorcrypt_wipe(secret, cypher_len);
	xorcrypt_wipe(reveal, cypher_len);

	free(secret);
	free(reveal);

}
