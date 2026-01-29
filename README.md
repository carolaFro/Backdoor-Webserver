## Overview

This project implements a simple HTTP web server in C with both normal request handling and a hidden backdoor mechanism. The goal is to understand how backdoors can be introduced at the application level, how they function, and—most importantly—how they can be detected and mitigated.

This project was completed as part of a computer security course, focusing on secure systems design and vulnerability awareness.

---

## Educational Purpose

This project is intended only for academic study and defensive security learning. It demonstrates how hidden functionality can be embedded in network services so that developers and security professionals can better recognize, analyze, and prevent such vulnerabilities in real-world systems.

It is not intended for deployment, misuse, or exploitation.

---

## Key Features

* Basic HTTP web server implemented in C
* Handles standard client requests under normal operation
* Includes a hidden backdoor trigger to demonstrate unauthorized control paths
* Modular structure separating server logic and configuration
* Built and managed using a Makefile

---

## Technologies Used

* **C (ANSI C)**
* **POSIX sockets**
* **Linux/Unix environment**
* **Makefile** for compilation and build automation

---

## Project Structure

```
.
├── normal_web_server.c     # Main web server implementation
├── normal_web_server.h     # Server definitions and constants
├── Makefile                # Build configuration
├── README.md
```

---

## Build Instructions

### Requirements

* GCC or compatible C compiler
* Linux / Unix-based system

### Compile

```bash
make
```

This will generate the server executable.

---

## Running the Server

```bash
./normal_web_server <port>
```

Once running, the server listens for incoming HTTP connections and processes requests according to its defined logic.

## Sending commands

From a browser type:

```bash
https://localhost:<port>/exec/ls
```

And this command should return the list of files from the current directory.

---

## Security Discussion

This project highlights several important security concepts:

* How hidden control paths (backdoors) can exist alongside normal functionality
* The importance of code reviews and audits
* Risks of insufficient input validation and undocumented features
* Why production systems must follow **secure coding standards**

---

## Limitations

* Minimal HTTP parsing
* No TLS/HTTPS support
* Designed for demonstration, not production use
* Intentionally includes insecure behavior for learning purposes

---

## Lessons Learned

* Even small C programs can introduce significant security risks
* Backdoors can be subtle and difficult to detect without careful inspection
* Secure design requires transparency, documentation, and defensive programming


