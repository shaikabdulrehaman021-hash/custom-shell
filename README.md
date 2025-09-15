# 🐚 Custom Shell in C++

A simple shell built in **C++** that mimics basic Linux shell behavior.  
This project demonstrates process creation, command execution, and handling built-in commands.  

---

## ✨ Features
- Custom shell prompt with current working directory  
- Built-in commands:
  - `cd <dir>` → change directory  
  - `help` → show help menu  
  - `exit` → quit the shell  
- Executes external programs (e.g., `ls`, `pwd`, `echo`) via **fork + execvp**  
- Error handling for invalid commands  

---

## 📂 Project Structure

custom-shell/
│── src/
│ └── main.cpp # Core shell implementation
│── Makefile # Build instructions
│── README.md # Documentation
│── myshell # Compiled binary


---

## ⚙️ Build & Run
```bash
# Clone the repository
git clone https://github.com/shaikabdulrehaman021-hash/custom-shell.git
cd custom-shell

# Build
make

# Run
./myshell


💻 Example Usage

myshell:/home/user$ ls -l
myshell:/home/user$ cd ..
myshell:/home$ pwd
myshell:/home$ help
myshell:/home$ exit


