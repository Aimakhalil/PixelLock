// PixelLock: image encryption using One-Time Pad (C++98, 24-bit BMP)
#include <iostream>
#include <fstream>
#include <string>
#include <cstdlib>   // rand, srand
#include <ctime>     // time
using namespace std;

int main() {
    string inFile, outFile, keyFile;
    char mode;

    cout << "Encrypt or Decrypt? (e/d): ";
    cin >> mode;
    if (mode != 'e' && mode != 'd') { cout << "Type e or d only.\n"; system("pause"); return 1; }

    cout << "Input image: ";
    cin >> inFile;
    cout << "Output image: ";
    cin >> outFile;
    cout << "Key file (e.g. key.bin): ";
    cin >> keyFile;

    if (inFile == outFile || inFile == keyFile || outFile == keyFile) {
        cout << "All three file names must be different.\n"; system("pause"); return 1;
    }

    ifstream fin(inFile.c_str(), ios::binary);
    if (!fin) { cout << "Input image not found.\n"; system("pause"); return 1; }

    ifstream keyIn;
    ofstream keyOut;
    if (mode == 'e') {
        if (ifstream(keyFile.c_str())) {   // one-time: never reuse a key
            cout << "Key file already exists. Use a new name.\n"; system("pause"); return 1;
        }
        keyOut.open(keyFile.c_str(), ios::binary);
        srand((unsigned)time(0));
    } else {
        keyIn.open(keyFile.c_str(), ios::binary);
        if (!keyIn) { cout << "Key file not found.\n"; system("pause"); return 1; }
    }

    ofstream fout(outFile.c_str(), ios::binary);
    char c, k;
    int count = 0;
    while (fin.get(c)) {
        if (count >= 54) {                 // keep BMP header unchanged
            if (mode == 'e') {
                k = (char)(rand() % 256);  // new random key byte
                keyOut.put(k);
            } else if (!keyIn.get(k)) {
                cout << "Wrong key file (too short).\n"; system("pause"); return 1;
            }
            c = c ^ k;                     // XOR: same step encrypts and decrypts
        }
        fout.put(c);
        count++;
    }
    fout.close();

    cout << "Done! Saved as " << outFile << "\n";
    system("pause");
    return 0;
}
