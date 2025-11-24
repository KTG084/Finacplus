
#include <iostream>
#include <string>
#include <cctype>
using namespace std;

class CipherRLE {
public:
    string caesarCipher(const string& text, int rotation) {
        string result = "";

        for (char ch : text) {
            if (isalpha(ch)) {
                if (isupper(ch)) {
                    result += char((ch - 'A' + rotation) % 26 + 'A');
                } else {
                    result += char((ch - 'a' + rotation) % 26 + 'a');
                }
            } else {
                result += ch;
            }
        }
        return result;
    }

    string runLengthEncoding(const string& text) {
        if (text.empty()) return "";

        string result = "";
        int count = 1;

        for (size_t i = 1; i < text.length(); i++) {
            if (text[i] == text[i - 1]) {
                count++;
            } else {
                result += text[i - 1];
                result += to_string(count);
                count = 1;
            }
        }

        result += text[text.length() - 1];
        result += to_string(count);

        return result;
    }

    string specialCipher(const string& text, int rotation) {
        string caesarResult = caesarCipher(text, rotation);
        cout << "After Caesar Cipher: " << caesarResult << endl;

        string rleResult = runLengthEncoding(caesarResult);
        return rleResult;
    }
};

int main() {
    CipherRLE cipher;

    string input1 = "AABCCC";
    int rotation1 = 3;

    cout << "Input: " << input1 << ", Rotation: " << rotation1 << endl;
    string output1 = cipher.specialCipher(input1, rotation1);
    cout << "Output: " << output1 << endl;
    cout << "Expected: D2E1F3" << endl << endl;

    string input2 = "HELLO";
    int rotation2 = 5;

    cout << "Input: " << input2 << ", Rotation: " << rotation2 << endl;
    string output2 = cipher.specialCipher(input2, rotation2);
    cout << "Output: " << output2 << endl << endl;

    string input3 = "AaBbCc";
    int rotation3 = 1;

    cout << "Input: " << input3 << ", Rotation: " << rotation3 << endl;
    string output3 = cipher.specialCipher(input3, rotation3);
    cout << "Output: " << output3 << endl;

    return 0;
}
