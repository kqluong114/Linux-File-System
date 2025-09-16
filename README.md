
# Linux File System Implementation

A C++ implementation of a custom Linux file system with client-server architecture, supporting multi-user access, file operations, and network communication.

## 🚀 Features

- **Multi-user Support**: Concurrent access with user authentication
- **File Operations**: Create, read, write, delete files and directories
- **Block-level Storage**: Efficient disk block management (FS_BLOCKSIZE)
- **Network Protocol**: Client-server communication over sockets
- **Thread Safety**: Boost threads for concurrent operations
- **Error Handling**: Comprehensive error checking and reporting

## 🛠️ Build Requirements

- **C++17** compatible compiler (g++ or clang++)
- **Boost Libraries** (Thread, System)
- **pthread** library

## 📦 Installation & Setup

1. **Clone the repository**:
   ```bash
   git clone https://github.com/kqluong114/Linux-File-System.git
   cd Linux-File-System
   ```

2. **Install dependencies**:
   ```bash
   # Ubuntu/Debian
   sudo apt-get update
   sudo apt-get install libboost-all-dev g++ make

   # macOS
   brew update
   brew install boost
   ```

3. **Build the project**:
   ```bash
   make clean
   make
   ```

4. **Create disk file** (if needed):
   ```bash
   # If file system not created
   ./createfs
   ```

## 🎯 Usage

### Start the File Server:
```bash
./fs
```
The server will display the port it's listening on (e.g., "Listening on port 34901")

### Run Test Clients:
Open new terminal windows and run:
```bash
# Replace 34901 with actual server port
./test1 localhost 34901
./test2 localhost 34901
./test3 localhost 34901
# ... up to test19
```

### Custom Client Implementation:
```cpp
#include <iostream>
#include <cassert>
#include "fs_client.h"

int main(int argc, char *argv[]) {
    char *server = argv[1];
    int server_port = atoi(argv[2]);
    
    // Initialize client connection
    fs_clientinit(server, server_port);
    
    // File system operations
    fs_create("user1", "/mydir", 'd');
    fs_create("user1", "/mydir/file.txt", 'f');
    
    const char *data = "Hello, File System!";
    fs_writeblock("user1", "/mydir/file.txt", 0, data);
    
    char read_data[FS_BLOCKSIZE];
    fs_readblock("user1", "/mydir/file.txt", 0, read_data);
    
    std::cout << "Read: " << read_data << std::endl;
    
    return 0;
}
```

## 🔧 API Reference

| Function | Description | Parameters |
|----------|-------------|------------|
| `fs_clientinit()` | Initialize server connection | `server` (char*), `port` (int) |
| `fs_create()` | Create file/directory | `username` (const char*), `path` (const char*), `type` (char, 'f' for file or 'd' for directory) |
| `fs_delete()` | Delete file/directory | `username` (const char*), `path` (const char*) |
| `fs_readblock()` | Read data block | `username` (const char*), `path` (const char*), `block` (int), `buffer` (void*) |
| `fs_writeblock()` | Write data block | `username` (const char*), `path` (const char*), `block` (int), `data` (const void*) |

## 🧪 Test Suite

The project includes 19 comprehensive test cases:

- **test1**: Basic file operations and error handling
- **test2-19**: Various scenarios including:
  - Directory operations
  - Nested file structures
  - Concurrent access patterns
  - Error condition testing
  - Boundary cases

## 🏗️ Architecture

### Server Components:
- **Network Layer**: Socket communication and request handling
- **File System Layer**: Inode management, block allocation
- **Thread Pool**: Boost-based concurrent request processing
- **Disk Manager**: Virtual disk I/O operations

### Client Components:
- **API Library**: User-friendly interface for FS operations
- **Network Client**: Socket communication with server
- **Session Management**: User authentication and state

## 📊 Performance Characteristics

- **Block Size**: FS_BLOCKSIZE (typically 4096 bytes)
- **Concurrent Users**: Multiple simultaneous connections
- **Thread Safety**: Boost mutexes and locks for data consistency
- **Disk Efficiency**: Optimized block allocation and caching

---

*For detailed API documentation, refer to the header files in the `include/` directory. For implementation details, examine the source code with extensive comments.*
