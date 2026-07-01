#include <iostream>
#include <fstream>
#include <string>

struct License {
    char username[32];
    unsigned int magic; // 0x4152494B
    unsigned char check_byte;
};

int main() {
    std::ifstream file("license.key", std::ios::binary);
    if (!file.is_open()) {
        std::cout << "[-] license.key not found!\n";
        return 0;
    }

    License lic;
    file.read(reinterpret_cast<char*>(&lic), sizeof(License));
    file.close();

    if (lic.magic != 0x4152494B) {
        std::cout << "[-] Invalid license file format!\n";
        return 1;
    }

    // Password : P@s$w0r(|12345
    const char* pattern = "P@s$w0r(|12345";
    unsigned char calc = 0;
    for (int i = 0; lic.username[i] != '\0' && i < 32; i++) {
        calc += (lic.username[i] ^ pattern[i % 14]);
    }

    if (lic.check_byte == calc && calc != 0 && std::string(lic.username) == "SoftwareBreaker") {
        std::cout << "[+] Registered to: " << lic.username << "\n";
        std::cout << "[+] Access Granted! Welcome.\n";
    } else {
        std::cout << "[-] Invalid key signature or unauthorized user!\n";
    }
    return 0;
}
