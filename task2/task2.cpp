#include <iostream>
#include <vector>
#include <string>
#include <cstring>
#include <iomanip>
#include <random>
#include <fstream>
#include <algorithm>
#include <array>

const int Nb = 4;
const int Nk = 4;
const int Nr = 10;

// S-Box таблица
const std::array<unsigned char, 256> Sbox = {
    0x63, 0x7c, 0x77, 0x7b, 0xf2, 0x6b, 0x6f, 0xc5, 0x30, 0x01, 0x67, 0x2b, 0xfe, 0xd7, 0xab, 0x76,
    0xca, 0x82, 0xc9, 0x7d, 0xfa, 0x59, 0x47, 0xf0, 0xad, 0xd4, 0xa2, 0xaf, 0x9c, 0xa4, 0x72, 0xc0,
    0xb7, 0xfd, 0x93, 0x26, 0x36, 0x3f, 0xf7, 0xcc, 0x34, 0xa5, 0xe5, 0xf1, 0x71, 0xd8, 0x31, 0x15,
    0x04, 0xc7, 0x23, 0xc3, 0x18, 0x96, 0x05, 0x9a, 0x07, 0x12, 0x80, 0xe2, 0xeb, 0x27, 0xb2, 0x75,
    0x09, 0x83, 0x2c, 0x1a, 0x1b, 0x6e, 0x5a, 0xa0, 0x52, 0x3b, 0xd6, 0xb3, 0x29, 0xe3, 0x2f, 0x84,
    0x53, 0xd1, 0x00, 0xed, 0x20, 0xfc, 0xb1, 0x5b, 0x6a, 0xcb, 0xbe, 0x39, 0x4a, 0x4c, 0x58, 0xcf,
    0xd0, 0xef, 0xaa, 0xfb, 0x43, 0x4d, 0x33, 0x85, 0x45, 0xf9, 0x02, 0x7f, 0x50, 0x3c, 0x9f, 0xa8,
    0x51, 0xa3, 0x40, 0x8f, 0x92, 0x9d, 0x38, 0xf5, 0xbc, 0xb6, 0xda, 0x21, 0x10, 0xff, 0xf3, 0xd2,
    0xcd, 0x0c, 0x13, 0xec, 0x5f, 0x97, 0x44, 0x17, 0xc4, 0xa7, 0x7e, 0x3d, 0x64, 0x5d, 0x19, 0x73,
    0x60, 0x81, 0x4f, 0xdc, 0x22, 0x2a, 0x90, 0x88, 0x46, 0xee, 0xb8, 0x14, 0xde, 0x5e, 0x0b, 0xdb,
    0xe0, 0x32, 0x3a, 0x0a, 0x49, 0x06, 0x24, 0x5c, 0xc2, 0xd3, 0xac, 0x62, 0x91, 0x95, 0xe4, 0x79,
    0xe7, 0xc8, 0x37, 0x6d, 0x8d, 0xd5, 0x4e, 0xa9, 0x6c, 0x56, 0xf4, 0xea, 0x65, 0x7a, 0xae, 0x08,
    0xba, 0x78, 0x25, 0x2e, 0x1c, 0xa6, 0xb4, 0xc6, 0xe8, 0xdd, 0x74, 0x1f, 0x4b, 0xbd, 0x8b, 0x8a,
    0x70, 0x3e, 0xb5, 0x66, 0x48, 0x03, 0xf6, 0x0e, 0x61, 0x35, 0x57, 0xb9, 0x86, 0xc1, 0x1d, 0x9e,
    0xe1, 0xf8, 0x98, 0x11, 0x69, 0xd9, 0x8e, 0x94, 0x9b, 0x1e, 0x87, 0xe9, 0xce, 0x55, 0x28, 0xdf,
    0x8c, 0xa1, 0x89, 0x0d, 0xbf, 0xe6, 0x42, 0x68, 0x41, 0x99, 0x2d, 0x0f, 0xb0, 0x54, 0xbb, 0x16
};

// Обратный S-Box
const std::array<unsigned char, 256> InvSbox = {
    0x52, 0x09, 0x6a, 0xd5, 0x30, 0x36, 0xa5, 0x38, 0xbf, 0x40, 0xa3, 0x9e, 0x81, 0xf3, 0xd7, 0xfb,
    0x7c, 0xe3, 0x39, 0x82, 0x9b, 0x2f, 0xff, 0x87, 0x34, 0x8e, 0x43, 0x44, 0xc4, 0xde, 0xe9, 0xcb,
    0x54, 0x7b, 0x94, 0x32, 0xa6, 0xc2, 0x23, 0x3d, 0xee, 0x4c, 0x95, 0x0b, 0x42, 0xfa, 0xc3, 0x4e,
    0x08, 0x2e, 0xa1, 0x66, 0x28, 0xd9, 0x24, 0xb2, 0x76, 0x5b, 0xa2, 0x49, 0x6d, 0x8b, 0xd1, 0x25,
    0x72, 0xf8, 0xf6, 0x64, 0x86, 0x68, 0x98, 0x16, 0xd4, 0xa4, 0x5c, 0xcc, 0x5d, 0x65, 0xb6, 0x92,
    0x6c, 0x70, 0x48, 0x50, 0xfd, 0xed, 0xb9, 0xda, 0x5e, 0x15, 0x46, 0x57, 0xa7, 0x8d, 0x9d, 0x84,
    0x90, 0xd8, 0xab, 0x00, 0x8c, 0xbc, 0xd3, 0x0a, 0xf7, 0xe4, 0x58, 0x05, 0xb8, 0xb3, 0x45, 0x06,
    0xd0, 0x2c, 0x1e, 0x8f, 0xca, 0x3f, 0x0f, 0x02, 0xc1, 0xaf, 0xbd, 0x03, 0x01, 0x13, 0x8a, 0x6b,
    0x3a, 0x91, 0x11, 0x41, 0x4f, 0x67, 0xdc, 0xea, 0x97, 0xf2, 0xcf, 0xce, 0xf0, 0xb4, 0xe6, 0x73,
    0x96, 0xac, 0x74, 0x22, 0xe7, 0xad, 0x35, 0x85, 0xe2, 0xf9, 0x37, 0xe8, 0x1c, 0x75, 0xdf, 0x6e,
    0x47, 0xf1, 0x1a, 0x71, 0x1d, 0x29, 0xc5, 0x89, 0x6f, 0xb7, 0x62, 0x0e, 0xaa, 0x18, 0xbe, 0x1b,
    0xfc, 0x56, 0x3e, 0x4b, 0xc6, 0xd2, 0x79, 0x20, 0x9a, 0xdb, 0xc0, 0xfe, 0x78, 0xcd, 0x5a, 0xf4,
    0x1f, 0xdd, 0xa8, 0x33, 0x88, 0x07, 0xc7, 0x31, 0xb1, 0x12, 0x10, 0x59, 0x27, 0x80, 0xec, 0x5f,
    0x60, 0x51, 0x7f, 0xa9, 0x19, 0xb5, 0x4a, 0x0d, 0x2d, 0xe5, 0x7a, 0x9f, 0x93, 0xc9, 0x9c, 0xef,
    0xa0, 0xe0, 0x3b, 0x4d, 0xae, 0x2a, 0xf5, 0xb0, 0xc8, 0xeb, 0xbb, 0x3c, 0x83, 0x53, 0x99, 0x61,
    0x17, 0x2b, 0x04, 0x7e, 0xba, 0x77, 0xd6, 0x26, 0xe1, 0x69, 0x14, 0x63, 0x55, 0x21, 0x0c, 0x7d
};

const unsigned char Rcon[11] = {
    0x00, 0x01, 0x02, 0x04, 0x08, 0x10, 0x20, 0x40, 0x80, 0x1b, 0x36
};

// Преобразование байтов в матрицу состояний
void BytesToMatrix(const unsigned char* input, unsigned char State[4][Nb]) {
    for (int i = 0; i < 4; i++) {
        for (int j = 0; j < Nb; j++) {
            State[j][i] = input[i * 4 + j];
        }
    }
}

// Преобразование матрицы состояний в байты
void MatrixToBytes(const unsigned char State[4][Nb], unsigned char* output) {
    for (int i = 0; i < 4; i++) {
        for (int j = 0; j < Nb; j++) {
            output[i * 4 + j] = State[j][i];
        }
    }
}

// Вывод состояния
void printState(const unsigned char state[4][Nb], const std::string& title) {
    std::cout << title << ":" << std::endl;
    for (int i = 0; i < 4; i++) {
        for (int j = 0; j < 4; j++) {
            std::cout << std::hex << std::setw(2) << std::setfill('0') << (int)state[i][j] << " ";
        }
        std::cout << std::endl;
    }
    std::cout << std::dec;
}

// Расширение ключа
void expand_key(const unsigned char* CipherKey, unsigned char RoundKey[Nr+1][4*Nb]) {
    unsigned char temp[4];
    
    for (int i = 0; i < 4 * Nk; i++) {
        RoundKey[0][i] = CipherKey[i];
    }
    
    for (int i = 1; i <= Nr; i++) {
        for (int j = 0; j < Nb; j++) {
            temp[j] = RoundKey[i - 1][j + 3 * Nb];
        }
        
        // RotWord
        unsigned char rotWord[4] = { temp[1], temp[2], temp[3], temp[0] };
        
        // SubWord
        for (int j = 0; j < 4; j++) {
            rotWord[j] = Sbox[rotWord[j]];
        }
        
        rotWord[0] ^= Rcon[i];
        
        for (int j = 0; j < Nb; j++) {
            RoundKey[i][j] = RoundKey[i - 1][j] ^ rotWord[j];
        }
        
        for (int j = Nb; j < 4 * Nb; j++) {
            RoundKey[i][j] = RoundKey[i - 1][j] ^ RoundKey[i][j - Nb];
        }
    }
}

// SubBytes
void sub_bytes(unsigned char State[4][Nb]) {
    for (int i = 0; i < 4; i++) {
        for (int j = 0; j < Nb; j++) {
            State[i][j] = Sbox[State[i][j]];
        }
    }
}

// InvSubBytes
void inv_sub_bytes(unsigned char State[4][Nb]) {
    for (int i = 0; i < 4; i++) {
        for (int j = 0; j < Nb; j++) {
            State[i][j] = InvSbox[State[i][j]];
        }
    }
}

// ShiftRows
void shift_rows(unsigned char State[4][Nb]) {
    for (int i = 1; i < 4; i++) {
        unsigned char temp[4];
        for (int j = 0; j < 4; j++) {
            temp[j] = State[i][(j + i) % 4];
        }
        for (int j = 0; j < 4; j++) {
            State[i][j] = temp[j];
        }
    }
}

// InvShiftRows
void inv_shift_rows(unsigned char State[4][Nb]) {
    for (int i = 1; i < 4; i++) {
        unsigned char temp[4];
        for (int j = 0; j < 4; j++) {
            temp[(j + i) % 4] = State[i][j];
        }
        for (int j = 0; j < 4; j++) {
            State[i][j] = temp[j];
        }
    }
}

// Умножение в поле Галуа
unsigned char gmul(unsigned char a, unsigned char b) {
    unsigned char p = 0;
    for (int i = 0; i < 8; i++) {
        if (b & 1) p ^= a;
        bool high = (a & 0x80);
        a <<= 1;
        if (high) a ^= 0x1b;
        b >>= 1;
    }
    return p;
}

// MixColumns
void mix_columns(unsigned char State[4][Nb]) {
    for (int c = 0; c < 4; c++) {
        unsigned char a0 = State[0][c];
        unsigned char a1 = State[1][c];
        unsigned char a2 = State[2][c];
        unsigned char a3 = State[3][c];
        
        State[0][c] = gmul(a0, 2) ^ gmul(a1, 3) ^ a2 ^ a3;
        State[1][c] = a0 ^ gmul(a1, 2) ^ gmul(a2, 3) ^ a3;
        State[2][c] = a0 ^ a1 ^ gmul(a2, 2) ^ gmul(a3, 3);
        State[3][c] = gmul(a0, 3) ^ a1 ^ a2 ^ gmul(a3, 2);
    }
}

// InvMixColumns
void inv_mix_columns(unsigned char State[4][Nb]) {
    for (int c = 0; c < 4; c++) {
        unsigned char a0 = State[0][c];
        unsigned char a1 = State[1][c];
        unsigned char a2 = State[2][c];
        unsigned char a3 = State[3][c];
        
        State[0][c] = gmul(a0, 0x0e) ^ gmul(a1, 0x0b) ^ gmul(a2, 0x0d) ^ gmul(a3, 0x09);
        State[1][c] = gmul(a0, 0x09) ^ gmul(a1, 0x0e) ^ gmul(a2, 0x0b) ^ gmul(a3, 0x0d);
        State[2][c] = gmul(a0, 0x0d) ^ gmul(a1, 0x09) ^ gmul(a2, 0x0e) ^ gmul(a3, 0x0b);
        State[3][c] = gmul(a0, 0x0b) ^ gmul(a1, 0x0d) ^ gmul(a2, 0x09) ^ gmul(a3, 0x0e);
    }
}

// AddRoundKey
void add_round_key(unsigned char State[4][Nb], const unsigned char* RoundKey) {
    for (int i = 0; i < 4; i++) {
        for (int j = 0; j < 4; j++) {
            State[j][i] ^= RoundKey[i * 4 + j];
        }
    }
}

// Шифрование блока
void encrypt_block(const unsigned char* input, unsigned char* output, const unsigned char RoundKey[Nr+1][4*Nb]) {
    unsigned char State[4][Nb];
    BytesToMatrix(input, State);
    
    add_round_key(State, RoundKey[0]);
    
    for (int round = 1; round <= 9; round++) {
        sub_bytes(State);
        shift_rows(State);
        mix_columns(State);
        add_round_key(State, RoundKey[round]);
    }
    
    sub_bytes(State);
    shift_rows(State);
    add_round_key(State, RoundKey[Nr]);
    
    MatrixToBytes(State, output);
}

// Дешифрование блока
void decrypt_block(const unsigned char* input, unsigned char* output, const unsigned char RoundKey[Nr+1][4*Nb]) {
    unsigned char State[4][Nb];
    BytesToMatrix(input, State);
    
    add_round_key(State, RoundKey[Nr]);
    
    for (int round = Nr - 1; round >= 1; round--) {
        inv_shift_rows(State);
        inv_sub_bytes(State);
        add_round_key(State, RoundKey[round]);
        inv_mix_columns(State);
    }
    
    inv_shift_rows(State);
    inv_sub_bytes(State);
    add_round_key(State, RoundKey[0]);
    
    MatrixToBytes(State, output);
}

// PKCS7 Padding
std::vector<unsigned char> pkcs7Pad(const std::vector<unsigned char>& data) {
    size_t padLen = 16 - (data.size() % 16);
    std::vector<unsigned char> padded = data;
    padded.insert(padded.end(), padLen, (unsigned char)padLen);
    return padded;
}

// PKCS7 Unpadding
std::vector<unsigned char> pkcs7Unpad(const std::vector<unsigned char>& data) {
    if (data.empty()) return {};
    size_t padLen = data.back();
    if (padLen > 16 || padLen > data.size()) return data;
    return std::vector<unsigned char>(data.begin(), data.end() - padLen);
}

// Генерация случайного ключа
void generateRandomKey(std::vector<unsigned char>& key) {
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<> dis(0, 255);
    key.resize(16);
    for (int i = 0; i < 16; i++) {
        key[i] = (unsigned char)dis(gen);
    }
}

// Генерация случайного IV
void generateRandomIV(std::vector<unsigned char>& iv) {
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<> dis(0, 255);
    iv.resize(16);
    for (int i = 0; i < 16; i++) {
        iv[i] = (unsigned char)dis(gen);
    }
}

// AES OFB шифрование
std::vector<unsigned char> aesOFBEncrypt(const std::vector<unsigned char>& plain, 
                                          const std::vector<unsigned char>& key,
                                          const std::vector<unsigned char>& iv) {
    unsigned char RoundKey[Nr+1][4*Nb];
    expand_key(key.data(), RoundKey);
    
    std::vector<unsigned char> cipher;
    std::vector<unsigned char> feedback = iv;
    
    std::cout << "\n============================================================" << std::endl;
    std::cout << "OFB Шифрование" << std::endl;
    std::cout << "============================================================" << std::endl;
    
    std::cout << "IV (hex): ";
    for (unsigned char b : iv) std::cout << std::hex << std::setw(2) << std::setfill('0') << (int)b;
    std::cout << std::dec << std::endl;
    
    size_t blocks = plain.size() / 16;
    
    for (size_t i = 0; i < blocks; i++) {
        unsigned char encryptedFeedback[16];
        encrypt_block(feedback.data(), encryptedFeedback, RoundKey);
        
        std::cout << "\nБлок " << i + 1 << ":" << std::endl;
        std::cout << "  Feedback до шифрования: ";
        for (int j = 0; j < 16; j++) std::cout << std::hex << std::setw(2) << std::setfill('0') << (int)feedback[j];
        std::cout << std::endl;
        
        std::cout << "  Зашифрованный feedback: ";
        for (int j = 0; j < 16; j++) std::cout << std::hex << std::setw(2) << std::setfill('0') << (int)encryptedFeedback[j];
        std::cout << std::dec << std::endl;
        
        std::vector<unsigned char> block(plain.begin() + i * 16, plain.begin() + (i + 1) * 16);
        
        std::cout << "  Блок открытого текста: ";
        for (unsigned char b : block) std::cout << std::hex << std::setw(2) << std::setfill('0') << (int)b;
        std::cout << std::dec << std::endl;
        
        for (int j = 0; j < 16; j++) {
            block[j] ^= encryptedFeedback[j];
        }
        
        std::cout << "  Блок шифротекста: ";
        for (unsigned char b : block) std::cout << std::hex << std::setw(2) << std::setfill('0') << (int)b;
        std::cout << std::dec << std::endl;
        
        cipher.insert(cipher.end(), block.begin(), block.end());
        feedback = block;
    }
    
    return cipher;
}

// AES OFB дешифрование
std::vector<unsigned char> aesOFBDecrypt(const std::vector<unsigned char>& cipher,
                                          const std::vector<unsigned char>& key,
                                          const std::vector<unsigned char>& iv) {
    unsigned char RoundKey[Nr+1][4*Nb];
    expand_key(key.data(), RoundKey);
    
    std::vector<unsigned char> plain;
    std::vector<unsigned char> feedback = iv;
    
    std::cout << "\n============================================================" << std::endl;
    std::cout << "OFB Дешифрование" << std::endl;
    std::cout << "============================================================" << std::endl;
    
    std::cout << "IV (hex): ";
    for (unsigned char b : iv) std::cout << std::hex << std::setw(2) << std::setfill('0') << (int)b;
    std::cout << std::dec << std::endl;
    
    size_t blocks = cipher.size() / 16;
    
    for (size_t i = 0; i < blocks; i++) {
        unsigned char encryptedFeedback[16];
        encrypt_block(feedback.data(), encryptedFeedback, RoundKey);
        
        std::cout << "\nБлок " << i + 1 << ":" << std::endl;
        std::cout << "  Feedback до шифрования: ";
        for (int j = 0; j < 16; j++) std::cout << std::hex << std::setw(2) << std::setfill('0') << (int)feedback[j];
        std::cout << std::endl;
        
        std::cout << "  Зашифрованный feedback: ";
        for (int j = 0; j < 16; j++) std::cout << std::hex << std::setw(2) << std::setfill('0') << (int)encryptedFeedback[j];
        std::cout << std::dec << std::endl;
        
        std::vector<unsigned char> block(cipher.begin() + i * 16, cipher.begin() + (i + 1) * 16);
        
        std::cout << "  Блок шифротекста: ";
        for (unsigned char b : block) std::cout << std::hex << std::setw(2) << std::setfill('0') << (int)b;
        std::cout << std::dec << std::endl;
        
        for (int j = 0; j < 16; j++) {
            block[j] ^= encryptedFeedback[j];
        }
        
        std::cout << "  Расшифрованный блок: ";
        for (unsigned char b : block) std::cout << std::hex << std::setw(2) << std::setfill('0') << (int)b;
        std::cout << std::dec << std::endl;
        
        plain.insert(plain.end(), block.begin(), block.end());
        feedback = cipher;  // В OFB обратная связь от шифротекста
    }
    
    return plain;
}

int main() {
    std::string text;
    std::cout << "Введите текст для шифрования (английский или русский): ";
    std::getline(std::cin, text);
    
    std::cout << "\nИсходный текст: " << text << std::endl;
    std::cout << "Длина исходного текста: " << text.length() << " байт" << std::endl;
    
    std::vector<unsigned char> key, iv;
    generateRandomKey(key);
    generateRandomIV(iv);
    
    std::cout << "\n============================================================" << std::endl;
    std::cout << "Сгенерированный ключ (hex): ";
    for (unsigned char b : key) std::cout << std::hex << std::setw(2) << std::setfill('0') << (int)b;
    std::cout << std::dec << std::endl;
    
    // Сохранение ключа в файл
    std::ofstream keyFile("aes_key.bin", std::ios::binary);
    if (keyFile.is_open()) {
        keyFile.write(reinterpret_cast<const char*>(key.data()), key.size());
        keyFile.close();
        std::cout << "Ключ сохранён в файл aes_key.bin" << std::endl;
    }
    
    std::vector<unsigned char> plainBytes(text.begin(), text.end());
    std::vector<unsigned char> padded = pkcs7Pad(plainBytes);
    
    std::cout << "\nДанные с дополнением PKCS7 (" << padded.size() << " байт): ";
    for (unsigned char b : padded) std::cout << std::hex << std::setw(2) << std::setfill('0') << (int)b;
    std::cout << std::dec << std::endl;
    
    // Шифрование
    std::vector<unsigned char> cipher = aesOFBEncrypt(padded, key, iv);
    
    std::cout << "\n============================================================" << std::endl;
    std::cout << "Финальный шифротекст (hex): ";
    for (unsigned char b : cipher) std::cout << std::hex << std::setw(2) << std::setfill('0') << (int)b;
    std::cout << std::dec << std::endl;
    std::cout << "Длина шифротекста: " << cipher.size() << " байт" << std::endl;
    
    // Дешифрование
    std::vector<unsigned char> decryptedPadded = aesOFBDecrypt(cipher, key, iv);
    std::vector<unsigned char> decrypted = pkcs7Unpad(decryptedPadded);
    std::string decryptedText(decrypted.begin(), decrypted.end());
    
    std::cout << "\n============================================================" << std::endl;
    std::cout << "Расшифрованный текст: " << decryptedText << std::endl;
    std::cout << "Длина расшифрованного текста: " << decryptedText.length() << " байт" << std::endl;
    
    std::cout << "\n============================================================" << std::endl;
    if (text == decryptedText) {
        std::cout << "УСПЕХ: Шифрование и дешифрование совпадают!" << std::endl;
    } else {
        std::cout << "ОШИБКА: Исходный и расшифрованный тексты не совпадают!" << std::endl;
    }
    
    return 0;
}
