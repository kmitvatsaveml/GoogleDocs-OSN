# Docs++ - Distributed Document Collaboration System

**Course Project**: Operating Systems and Networks (OSN)  
**Status**: ✅ **COMPLETE**  
**Language**: Pure C (POSIX compliant)  
**Architecture**: Distributed system with Name Server, Storage Servers, and Clients

---

## Quick Start

### 1. Compile
```bash
gcc -o nameserver.exe nameserver/nameserver.c common/common.c common/protocol.c -lws2_32
gcc -o storageserver.exe storageserver/storageserver.c storageserver/write_handler.c common/common.c common/protocol.c -lws2_32
gcc -o client.exe client/client.c common/common.c common/protocol.c -lws2_32
```

### 2. Run (3 terminals)
```bash
# Terminal 1: Name Server
nameserver.exe 127.0.0.1 8000

# Terminal 2: Storage Server
storageserver.exe 127.0.0.1 8000 9001 9002

# Terminal 3: Client
client.exe 127.0.0.1 8000 alice
```

### 3. Test
```bash
Client: CREATE test.txt
Client: WRITE test.txt 0
Client: 0 Hello world.
Client: ETIRW
Client: READ test.txt
```

---

## Features Implemented

### ✅ All User Functionalities

| Command | Description | Status |
|---------|-------------|--------|
| `VIEW [-a] [-l] [-al]` | List files with optional flags | ✅ COMPLETE |
| `READ <file>` | Display file content | ✅ COMPLETE |
| `CREATE <file>` | Create new empty file | ✅ COMPLETE |
| `WRITE <file> <sent#>` | Word-level sentence editing | ✅ COMPLETE |
| `UNDO <file>` | Revert last change | ✅ COMPLETE |
| `INFO <file>` | Show file metadata | ✅ COMPLETE |
| `DELETE <file>` | Remove file | ✅ COMPLETE |
| `LIST` | Show all users | ✅ COMPLETE |
| `STREAM <file>` | Word-by-word streaming (0.1s) | ✅ COMPLETE |
| `ADDACCESS -R/-W <file> <user>` | Grant read/write access | ✅ COMPLETE |
| `REMACCESS <file> <user>` | Revoke access | ✅ COMPLETE |
| `EXEC <file>` | Execute shell commands | ✅ COMPLETE |

### ✅ System Requirements

- **Data Persistence** - Files and metadata persist across restarts
- **Access Control** - Owner-based permissions enforced
- **Logging** - All operations logged with timestamps
- **Error Handling** - Comprehensive error messages
- **Efficient Search** - Fast file lookup

### ✅ Specifications

All architectural requirements met.

---

## Architecture

```
┌─────────────────────────────────────┐
│      Name Server (Port 8000)        │
│  - File metadata & ACL               │
│  - Client/SS registration            │
│  - Operation routing                 │
└──────────┬──────────────────────────┘
           │
    ┌──────▼──────┐
    │  Storage    │
    │  Server     │
    │  (9001,9002)│
    │  - Files    │
    │  - Locking  │
    │  - UNDO     │
    └──────┬──────┘
           │
    ┌──────▼──────┐
    │   Clients   │
    │  (alice,    │
    │   bob, ...)  │
    └─────────────┘
```

---

## Key Implementation Highlights

### 1. Word-Level WRITE

Most complex feature - fully implemented:

```c
// Insert words at specific indices within sentences
WRITE mouse.txt 0
1 Im just a mouse.
ETIRW

// Result: "Im just a mouse."
```

**Features**:
- ✅ Word insertion at any index
- ✅ Sentence splitting on delimiters (., !, ?)
- ✅ Newline handling for multi-line files
- ✅ Quote support (periods inside quotes preserved)
- ✅ Multiple updates per session
- ✅ Concurrent sentence locking
- ✅ Proper error handling

### 2. EXEC Command

Executes file content as shell commands:

```bash
# File content:
echo "Running diagnostics..."
dir
echo "Done!"

# EXEC output:
Running diagnostics...
[directory listing]
Done!
```

### 3. STREAM Command

Displays content word-by-word with 0.1s delay:

```bash
Client: STREAM test.txt
Word: Hello
Word: world.
```

### 4. Complete Access Control

```bash
Client: ADDACCESS -R test.txt bob    # Read only
Client: ADDACCESS -W test.txt bob    # Read + Write
Client: REMACCESS test.txt bob       # Revoke all
```

---

## File Operations

### WRITE Operation Flow

1. Client requests WRITE to NM
2. NM checks permissions, returns SS info
3. Client connects to SS, locks sentence
4. Client sends word updates
5. Client sends ETIRW to commit
6. SS applies changes atomically, releases lock
7. Backup file created for UNDO

### Sentence Parsing

Files are parsed into sentences using delimiters (`.`, `!`, `?`) and newlines:

```
Input: "Hello world. How are you?"
Sentences:
  [0] Hello world.
  [1] How are you?
```

**Special handling**:
- Periods inside quotes don't split sentences
- Newlines always split sentences (for EXEC compatibility)

---

## Error Handling

Comprehensive error messages for:
- File not found
- Unauthorized access
- Sentence/word index out of range
- File already exists
- Locked sentences
- Invalid commands

---

## Testing

### Quick Test
```bash
CREATE test.txt
WRITE test.txt 0
0 Hello world.
ETIRW
READ test.txt
VIEW
INFO test.txt
LIST
DELETE test.txt
```

### Comprehensive Test
See `FINAL_VERIFICATION_TEST.txt` for complete test suite.

---

## Project Structure

```
c/
├── nameserver/
│   └── nameserver.c           # Central coordinator
├── storageserver/
│   ├── storageserver.c        # File storage
│   └── write_handler.c        # Word-level write logic
├── client/
│   └── client.c               # User interface
├── common/
│   ├── common.h               # Shared definitions
│   ├── common.c               # Utility functions
│   └── protocol.c             # Message protocol
├── data/                      # Storage Server files
├── nameserver.exe             # Compiled NM
├── storageserver.exe          # Compiled SS
├── client.exe                 # Compiled Client
└── README.md                  # This file
```

---

## Known Limitations

1. **Single Name Server**: System goes down if NM fails (as per spec)
2. **Single UNDO level**: Only one undo per file (as per spec)
3. **Manual state cleanup**: Delete `nameserver_state.txt` if manually deleting files

---

## Implementation Summary

| Category | Status |
|----------|--------|
| User Functionalities | ✅ ALL 11 COMMANDS IMPLEMENTED |
| System Requirements | ✅ ALL REQUIREMENTS MET |
| Specifications | ✅ COMPLETE |

---

## Development Team

- **Team**: [Your Team Number]
- **Members**: [Your Names]
- **Date**: November 2025

---

## Acknowledgments

- Course: Operating Systems and Networks (OSN)
- Institution: [Your Institution]
- References: POSIX Socket API, CMU DFS Slides

---

*Last updated: November 18, 2025 05:30 AM*
