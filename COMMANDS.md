# 📖 Docs++ Command Reference

## ✅ Implemented Commands

### 1. VIEW [flags]
**Purpose**: List files accessible to user

**Flags**:
- (none): Shows files user has access to
- `-a`: Show ALL files on system
- `-l`: Show detailed list with metadata
- `-al`: Show all files with details

**Examples**:
```
alice> VIEW
--> document.txt
--> report.txt

alice> VIEW -a
--> document.txt
--> report.txt
--> bob_file.txt

alice> VIEW -l
---------------------------------------------------------
|  Filename  | Words | Chars | Last Access Time | Owner |
|------------|-------|-------|------------------|-------|
| document.txt |   0   |   0   | 2025-11-12 01:00 | alice |
---------------------------------------------------------
```

**Status**: ✅ Fully implemented

---

### 2. CREATE <filename>
**Purpose**: Create a new empty file

**Usage**:
```
alice> CREATE myfile.txt
File created successfully!
```

**Behavior**:
- Creates empty file on least-loaded storage server
- User becomes owner with full access
- File persisted to disk immediately

**Errors**:
- File already exists
- No storage servers available

**Status**: ✅ Fully implemented

---

### 3. READ <filename>
**Purpose**: Read and display file contents

**Usage**:
```
alice> READ myfile.txt
Hello, World!
This is the file content.
```

**Behavior**:
- Checks read access
- Returns SS info to client
- Client connects directly to SS
- Displays file content

**Errors**:
- File not found
- Permission denied: no read access
- Storage server not found

**Status**: ✅ Fully implemented

---

### 4. DELETE <filename>
**Purpose**: Delete a file (owner only)

**Usage**:
```
alice> DELETE myfile.txt
File deleted successfully
```

**Behavior**:
- Only owner can delete
- Forwards to storage server
- Removes from metadata
- Cleans up access lists

**Errors**:
- File not found
- Permission denied: only owner can delete
- Storage server not found

**Status**: ✅ Fully implemented

---

### 5. INFO <filename>
**Purpose**: Display detailed file metadata

**Usage**:
```
alice> INFO myfile.txt
--> File: myfile.txt
--> Owner: alice
--> Created: 2025-11-12 01:00
--> Last Modified: 2025-11-12 01:00
--> Size: 150 bytes
--> Words: 25, Chars: 145
--> Access: alice (RW), bob (R)
--> Last Accessed: 2025-11-12 01:05 by alice
```

**Shows**:
- Filename, Owner
- Timestamps (created, modified, accessed)
- Size, word count, character count
- Access list with permissions
- Last accessed by user

**Errors**:
- File not found
- Permission denied (if no access)

**Status**: ✅ Fully implemented

---

### 6. LIST
**Purpose**: List all registered users

**Usage**:
```
alice> LIST
Registered users:
--> alice
--> bob
--> charlie
```

**Behavior**:
- Shows all users who have connected
- Users persist across restarts

**Status**: ✅ Fully implemented

---

### 7. ADDACCESS <-R|-W> <filename> <username>
**Purpose**: Grant read or write access to another user

**Flags**:
- `-R`: Grant read-only access
- `-W`: Grant read+write access

**Usage**:
```
alice> ADDACCESS -R report.txt bob
Access granted: bob can now read report.txt

alice> ADDACCESS -W document.txt charlie
Access granted: charlie can now read/write document.txt
```

**Behavior**:
- Only owner can add access
- Write permission includes read
- Updates access list immediately
- State saved to disk

**Errors**:
- File not found
- Permission denied: only owner can modify access
- Invalid permission type (use -R or -W)
- Access list full (max 50 users per file)

**Status**: ✅ Fully implemented

---

### 8. REMACCESS <filename> <username>
**Purpose**: Revoke user's access to a file

**Usage**:
```
alice> REMACCESS report.txt bob
Access revoked: bob can no longer access report.txt
```

**Behavior**:
- Only owner can remove access
- Removes user from access list
- State saved immediately

**Errors**:
- File not found
- Permission denied: only owner can modify access
- User does not have access to this file

**Status**: ✅ Fully implemented

---

## ⏳ Not Yet Implemented

### 9. WRITE <filename> <sentence_number>
**Purpose**: Edit a specific sentence in a file

**Planned Usage**:
```
alice> WRITE report.txt 5
Entering write mode for sentence 5...
Type: <word_index> <new_word>
Example: 3 hello
Type 'ETIRW' to finish
```

**Status**: ❌ Not implemented (30 points available)

---

### 10. UNDO <filename>
**Purpose**: Revert last change to a file

**Planned Usage**:
```
alice> UNDO report.txt
File reverted to previous version
```

**Status**: ❌ Not implemented (15 points available)

---

### 11. STREAM <filename>
**Purpose**: Display file content word-by-word with delay

**Planned Usage**:
```
alice> STREAM report.txt
Hello... World... This... is... a... test...
```

**Status**: ❌ Not implemented (15 points available)

---

### 12. EXEC <filename>
**Purpose**: Execute file contents as shell commands on Name Server

**Planned Usage**:
```
alice> EXEC script.sh
Executing commands...
Output: [command results]
```

**Status**: ❌ Not implemented (15 points available)

---

## 🎮 General Commands

### help
**Purpose**: Show available commands

**Usage**:
```
alice> help
Available commands:
  VIEW [flags]           - List files
  CREATE <filename>      - Create new file
  READ <filename>        - Read file content
  ...
```

### exit
**Purpose**: Disconnect from server

**Usage**:
```
alice> exit
Goodbye!
```

---

## 🔐 Access Control Summary

### Permission Levels:
1. **Owner**: Full access (read, write, delete, manage access)
2. **Read (-R)**: Can read file, see in VIEW
3. **Write (-W)**: Can read and write file
4. **No Access**: Cannot see or access file

### Access Rules:
- Owner always has full access
- Only owner can DELETE
- Only owner can ADDACCESS/REMACCESS
- Write permission includes read permission
- VIEW without -a only shows files you have access to
- VIEW -a shows all files (but you still can't access them without permission)

---

## 💡 Usage Tips

### For File Owners:
```
# Create a private file
alice> CREATE private.txt

# Share read-only
alice> ADDACCESS -R private.txt bob

# Upgrade to read/write
alice> ADDACCESS -W private.txt bob

# Revoke access
alice> REMACCESS private.txt bob

# Delete when done
alice> DELETE private.txt
```

### For Collaborators:
```
# Check what you have access to
bob> VIEW

# See all files (even without access)
bob> VIEW -a

# Check file details
bob> INFO project.txt

# Read file content
bob> READ project.txt
```

### For Administrators:
```
# Check all users
admin> LIST

# Check who can access a file
admin> INFO sensitive.txt

# See all files in system
admin> VIEW -a

# See detailed file list
admin> VIEW -al
```

---

## 🚨 Error Messages

### Common Errors:

**"File not found"**
- File doesn't exist
- Typo in filename
- File was deleted

**"Permission denied: no read access"**
- You don't have access to the file
- Ask owner for ADDACCESS

**"Permission denied: only owner can delete"**
- Only file owner can delete
- Contact owner if needed

**"Permission denied: only owner can modify access"**
- Only owner can ADDACCESS/REMACCESS
- You cannot share files you don't own

**"File already exists"**
- CREATE failed because file exists
- Use different filename or DELETE old file

**"Invalid permission type (use -R or -W)"**
- ADDACCESS flag must be -R or -W
- Example: ADDACCESS -R file.txt user

---

## 📊 Command Comparison

| Command | Owner Only | Needs Access | Creates Data | Network Calls |
|---------|-----------|--------------|--------------|---------------|
| VIEW | No | No (for -a) | No | NM only |
| CREATE | No | No | Yes | NM → SS |
| READ | No | Yes (Read) | No | NM → Client → SS |
| DELETE | Yes | N/A | No | NM → SS |
| INFO | No | Yes | No | NM only |
| LIST | No | No | No | NM only |
| ADDACCESS | Yes | N/A | No | NM only |
| REMACCESS | Yes | N/A | No | NM only |

---

## 🎯 Quick Reference Card

```
┌─────────────────────────────────────────────────┐
│           DOCS++ QUICK REFERENCE                │
├─────────────────────────────────────────────────┤
│ File Operations:                                │
│   VIEW [flags]           List files             │
│   CREATE <file>          New file               │
│   READ <file>            Show content           │
│   DELETE <file>          Remove file (owner)    │
│   INFO <file>            Show metadata          │
│                                                 │
│ Access Control:                                 │
│   ADDACCESS -R <file> <user>   Grant read      │
│   ADDACCESS -W <file> <user>   Grant write     │
│   REMACCESS <file> <user>      Revoke access   │
│                                                 │
│ System:                                         │
│   LIST                   Show users             │
│   help                   Show commands          │
│   exit                   Disconnect             │
│                                                 │
│ Flags:                                          │
│   -a     Show all files                         │
│   -l     Detailed list                          │
│   -R     Read permission                        │
│   -W     Write permission                       │
└─────────────────────────────────────────────────┘
```

---

**Last Updated**: Nov 12, 2025, 1:04 AM  
**Version**: 1.0 (Phase 2 Complete)  
**Status**: 8/12 commands implemented
