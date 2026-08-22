### 🛡️ OPERATIONAL BLUEPRINT

* 👁️ *Stealth Injection* — Modifies the least significant bits (LSB) of raster pixel arrays to embed target byte arrays.
* 🛡️ *Validation Protocols* — Strict size constraints and header verification checks before data manipulation.
* 📦 *Encapsulated Architecture* — Decoupled processing layers utilizing custom structural layouts and abstract definitions.

---

### 🧬 SYSTEM MANIFEST

### ⚡ COMPILATION & TERMINAL INJECTION

#### 1. Compile Core Modules
Initialize and bind your source code dependencies using the compiler interface:
bash
gcc test_encode.c encode.c decode.c -o stego_core


#### 2. Execute Data Injection (Encode)
bash
./stego_core -e beautiful.bmp secret.txt stego.bmp


#### 3. Execute Extraction Routine (Decode)
bash
./stego_core -d stego.bmp output.txt


---
⚠️ *CRITICAL USER NOTICE: Ensure source canvases provide sufficient byte
