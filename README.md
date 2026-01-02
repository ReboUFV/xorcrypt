# XORCrypt 
A powerful, lightweight C library for performing repeating-key XOR encryption.

## Security Disclaimer  
**Educational Purposes Only:** This project is intended for educational use regarding bitwise operations. XOR-based encryption is **not** cryptographically secure for sensitive data and should not be used in production environments to protect high-value information.

---

## Build & Installation  
The project comes with an example implementation of the library. This project includes a `Makefile` configured for GCC (MinGW on Windows).

1. **Compile the project:**
   ```bash
   mingw32-make 
   ```

2. **Run the demo:**
    ```bash
    ./xor_tool.exe "Your message here"
    ```

3. **Clean build files:**
    ```bash
    mingw32-make clean
    ```


## How it Works:

This library leverages the fundamental properties of bitwise operations to transform data. Understanding the "why" behind the code is key to understanding the cipher's behavior.

### 1. The XOR Inverse Property
The core of the algorithm is the **Bitwise XOR (`^`)** operation. In Boolean logic, XOR is its own inverse. This means that applying the same key twice restores the original value:

$$A \oplus B = C$$
$$C \oplus B = A$$

Because of this property, the encryption and decryption processes use the exact same mathematical logic.



### 2. Rotating Key Mechanism 
To handle messages longer than the key, the library implements a **Rotating Key**. Instead of stopping at the end of the key, the algorithm uses the modulo operator (`%`) to "cycle" back to the beginning of the key for each subsequent byte of plaintext.

**Logic Visualization:**
```text
Plaintext:  H  e  l  l  o     W  o  r  l  d
Key (WTF):  W  T  F  W  T  F  W  T  F  W  T
            -------------------------------
Operation:  H^W e^T l^F l^W o^T ...
```

## API Reference

The `xorcrypt` library is divided into two sections: the Core API for encryption/decryption logic and the Utility/Security functions for data visualization and memory safety.

### 1. Core API
These functions handle the transformation of data. They are wrappers around a private internal engine to ensure code clarity for the developer.



#### `void xorcrypt_encrypt(const uint8_t* input, uint8_t* output, size_t len, const uint8_t* key, size_t key_len)`
Transforms plaintext into ciphertext using bitwise XOR operations.
- **`input`**: Pointer to the source data. Marked as `const` to guarantee the original message is not modified.
- **`output`**: Pointer to a pre-allocated buffer where the encrypted result will be stored.
- **`len`**: The number of bytes to process.
- **`key`**: The secret key used for encryption.
- **`key_len`**: The length of the key. The algorithm automatically rotates the key if it is shorter than the input.

#### `void xorcrypt_decrypt(const uint8_t* input, uint8_t* output, size_t len, const uint8_t* key, size_t key_len)`
Recovers plaintext from a ciphertext buffer. Because XOR is its own inverse, the mathematical operation is identical to `xorcrypt_encrypt`. It is provided as a separate function to improve the readability and "self-documentation" of the user's code.

---

### 2. Utility & Security Functions
These tools are designed to help with debugging binary data and maintaining high security standards.

#### `void xorcrypt_hex_dump(const uint8_t* data, size_t len)`
Visualizes the contents of a buffer by printing its hexadecimal representation (e.g., `1F 3A 00 FF`) to the terminal.
- **Why it's needed**: Since encrypted data often contains null bytes (`00`) or control characters that break standard `printf("%s")` calls, a hex dump is the only reliable way to view the ciphertext.

#### `void xorcrypt_str_dump(const uint8_t* data, size_t len)`
Prints a buffer as ASCII characters, safely wrapped in boundaries: `|...|`.
- **Safety Logic**: The function checks every byte. If a character is within the printable ASCII range (32 to 126), it is displayed. Otherwise, it is replaced by a placeholder (`.`) to prevent the terminal from glitching or beeping due to non-printable binary data.



#### `void xorcrypt_wipe(uint8_t* buffer, size_t len)`
Securely overwrites a memory buffer with zeros.
- **Security Context**: This is a critical security step. Plaintext messages and keys should be "wiped" from RAM using this function before the memory is `free()`-d or goes out of scope, preventing sensitive data from being recovered by other processes.

## Contributing

If you want to help out, I’d love to see your ideas. Feel free to open a Pull Request.

### A few things to keep in mind:
- **Type Safety**: Maintain the use of `uint8_t` and `size_t` for all data processing to ensure cross-platform consistency.
- **Memory Hygiene**: Any new feature involving sensitive data must implement a corresponding cleanup/wipe procedure.
- **Code Style**: Please follow the existing naming convention (`xorcrypt_prefix`).
- **Test your code**: Make sure it compiles with the `Makefile` before sending it over.
- **Documentation**: Update the API Reference section if any function signatures are modified.

If you have a big idea, maybe open an "Issue" first so we can chat about it. Thanks for checking out my work!

*By contributing to this project, you agree that your contributions will be licensed under the project's MIT License.*

## License
Distributed under the MIT License. See LICENSE for more information.
