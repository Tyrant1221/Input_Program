#include <fstream>
#include <iostream>
#include <string>

int main() {
    const std::string sourceFile = "CSC450_CT5_mod5.txt";
    const std::string reversedFile = "CSC450-mod5-reverse.txt";

    std::string userInput;
    std::cout << "Enter text to append: ";
    if (!std::getline(std::cin, userInput)) {
        std::cerr << "Failed to read input.\n";
        return 1;
    }


    std::ofstream out(sourceFile, std::ios::app);
    if (!out) {
        std::cerr << "Could not open " << sourceFile << " for appending.\n";
        return 1;
    }
    out << userInput << '\n';
    out.close();


    std::ifstream in(sourceFile, std::ios::binary);
    if (!in) {
        std::cerr << "Could not open " << sourceFile << " for reading.\n";
        return 1;
    }

    std::string data;
    char ch;
    while (in.get(ch)) {
        data.push_back(ch);
    }
    in.close();


    std::string reversed;
    reversed.reserve(data.size());
    for (std::size_t i = data.size(); i > 0; --i) {
        reversed.push_back(data[i - 1]);
    }


    std::ofstream revOut(reversedFile, std::ios::binary | std::ios::trunc);
    if (!revOut) {
        std::cerr << "Could not open " << reversedFile << " for writing.\n";
        return 1;
    }
    revOut.write(reversed.data(), reversed.size());
    revOut.close();

    std::cout << "Done. Wrote " << reversedFile << "\n";
    return 0;
}
