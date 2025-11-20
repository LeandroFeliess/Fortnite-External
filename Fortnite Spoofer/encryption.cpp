#include "encryption.hpp"
#include <ntifs.h>
#include <cstring>

namespace encryption
{
	void SimpleXOR::encrypt(void* data, size_t size, const uint8_t* key, size_t key_size)
	{
		if (!data || !key || size == 0 || key_size == 0)
			return;

		uint8_t* data_bytes = static_cast<uint8_t*>(data);
		for (size_t i = 0; i < size; ++i)
		{
			data_bytes[i] ^= key[i % key_size];
		}
	}

	void SimpleXOR::decrypt(void* data, size_t size, const uint8_t* key, size_t key_size)
	{
		// XOR is symmetric
		encrypt(data, size, key, key_size);
	}

	bool AES::encrypt(const void* plaintext, size_t plaintext_size,
		const void* key, size_t key_size, void* ciphertext, size_t* ciphertext_size)
	{
		// Simplified AES implementation
		// Real implementation would use Windows CNG or similar
		// This is a placeholder
		
		if (!plaintext || !key || !ciphertext || !ciphertext_size)
			return false;

		// For now, use XOR as placeholder
		// Real AES would require proper implementation
		RtlCopyMemory(ciphertext, plaintext, plaintext_size);
		SimpleXOR::encrypt(ciphertext, plaintext_size, static_cast<const uint8_t*>(key), key_size);
		*ciphertext_size = plaintext_size;

		return true;
	}

	bool AES::decrypt(const void* ciphertext, size_t ciphertext_size,
		const void* key, size_t key_size, void* plaintext, size_t* plaintext_size)
	{
		if (!ciphertext || !key || !plaintext || !plaintext_size)
			return false;

		RtlCopyMemory(plaintext, ciphertext, ciphertext_size);
		SimpleXOR::decrypt(plaintext, ciphertext_size, static_cast<const uint8_t*>(key), key_size);
		*plaintext_size = ciphertext_size;

		return true;
	}

	void generate_key(uint8_t* key, size_t key_size)
	{
		if (!key || key_size == 0)
			return;

		// Use RTL random for key generation
		for (size_t i = 0; i < key_size; ++i)
		{
			key[i] = static_cast<uint8_t>(RtlRandomEx(reinterpret_cast<PULONG>(&i)) & 0xFF);
		}
	}
}

