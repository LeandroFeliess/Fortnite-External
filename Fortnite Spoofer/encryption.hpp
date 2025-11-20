#pragma once
#include <ntifs.h>
#include <cstdint>
#include <array>

namespace encryption
{
	// Simple XOR encryption for driver communication
	class SimpleXOR
	{
	public:
		static void encrypt(void* data, size_t size, const uint8_t* key, size_t key_size);
		static void decrypt(void* data, size_t size, const uint8_t* key, size_t key_size);
	};
	
	// AES encryption (for more secure communication)
	class AES
	{
	public:
		static bool encrypt(const void* plaintext, size_t plaintext_size, 
			const void* key, size_t key_size, void* ciphertext, size_t* ciphertext_size);
		static bool decrypt(const void* ciphertext, size_t ciphertext_size,
			const void* key, size_t key_size, void* plaintext, size_t* plaintext_size);
	};
	
	// Generate random key
	void generate_key(uint8_t* key, size_t key_size);
}

