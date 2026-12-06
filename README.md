# 🍛 Setup CMake & Run — WartegIn

**1. Install CMake**
Buka **PowerShell** di folder project `WartegIn`, lalu jalankan:
```powershell
winget install -e --id Kitware.CMake
```
⚠️ *Tutup dan buka ulang PowerShell setelah selesai install agar `cmake` terbaca.*

**2. Cek Compiler (`g++` & `mingw32-make`)**
Pastikan keduanya memunculkan versi tanpa error:
```powershell
g++ --version; mingw32-make --version
```

**3. Build & Run**
```powershell
Remove-Item -Recurse -Force build -ErrorAction SilentlyContinue
cmake -S . -B build -G "MinGW Makefiles"
cmake --build build
./build/WartegIn.exe
```

**🔄 Kalau habis edit kode, cukup jalankan:**
```powershell
cmake --build build; if ($?) { ./build/WartegIn.exe }
```
