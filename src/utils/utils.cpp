#include "../header/utils.h"
#include <iostream>
#include <cstdlib>
#include <string>
#include <limits>
#include <thread>
#include <chrono>


// # itu namanya preprocessor directive
// intinay baris yang ada # di depannya kayak #if itu baris bakalan di eksekusi di proses sebelum kode di compile 
// biar ketauan dr awal mau pake if yang mana sesuai kalian make nya di mana ya 

#ifdef _WIN32
    #include <conio.h>
#else 
    #include <termios.h>  
    #include <unistd.h>
    #include <cstdio>
#endif

using namespace std;

void clearScreen(){
    #ifdef _WIN32
        system("cls");
    #else 
        system("clear");
    #endif
}


void garis(char karakter, int panjang){
    for (int i = 1; i<= panjang; i++){
        cout << karakter;
    }
    cout << endl;
}


void pauseFunc(){
    cout << "Press Any Key to Continue ....." << endl;
    cin.get();
}


string inputPassword(){
    string password = "";
    char ch;

    #ifdef _WIN32
        while(true){
            ch = _getch();

            if (ch == '\r'){
                cout << endl;
                break;
            } else if (ch == '\b'){
                if(!password.empty()){
                    password.pop_back();
                    cout << "\b \b" << flush; 
                }
            } else if (ch >= 32 && ch <= 126){
                password += ch;
                cout << '*' << flush;
            }

        }
    #else
        termios oldt, newt;
        tcgetattr(STDIN_FILENO, &oldt);          // 1. Simpan settingan terminal sekarang
        newt = oldt;                             // 2. Copy settingan untuk dimodifikasi
        newt.c_lflag &= ~(ICANON | ECHO);        // 3. Matiin mode tunggu-Enter & mode Echo
        tcsetattr(STDIN_FILENO, TCSANOW, &newt); // 4. Terapkan settingan baru langsung

            while(true){
                ch = getchar();
                
                if(ch == '\n' || ch == '\r'){
                    cout << endl;
                    break;
                } else if (ch == 127 || ch == '\b'){
                    if(!password.empty()){
                        password.pop_back();
                        cout << "\b \b" << flush;
                    }
                } else if (ch >= 32 && ch <= 126){
                    password += ch;
                    cout << '*' << flush;
                }
            }

            tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    #endif

    return password;
}


// pake ini buat bersiihin enter tiap ada input atau cin cin nan biar gak ngebug tak terduga ya 
void bersihkanEnterBuffer(){
    if (cin.fail()) {
        cin.clear(); // Cabut status error pada cin supaya ignore() mau jalan lagi
    }
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}



void loadingSpinner(int durasiDetik) {
    char simbol[] = {'|', '/', '-', '\\'};
    int totalIterasi = durasiDetik * 10;

    cout << "Memproses data ";
    for (int i = 0; i < totalIterasi; ++i) {
        cout << "\b" << simbol[i % 4] << flush;
        this_thread::sleep_for(chrono::milliseconds(100));
    }
}

