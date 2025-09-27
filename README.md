# qSim – Queue Simulation in C

This project is a **queue simulation program** written in C.  
It demonstrates how to model customers, events, queues, tellers, and statistics in a modular way.

---

## 📂 Project Structure

qSim/

├── Makefile

├── optional.gitignore

├── bin/

├── include/

│ ├── customer.h

│ ├── event.h

│ ├── queue.h

│ ├── stats.h

│ └── teller.h

└── src/

├── customer.c
 
├── event.c
 
├── main.c
 
├── queue.c
 
├── stats.c
 
└── teller.c
 

 ---

## ⚙️ Build Instructions
To compile the project, simply run:

```bash
make
```

This will compile all source files in src/ and generate the executable (e.g., qSim.out).

```bash
make clean
```
