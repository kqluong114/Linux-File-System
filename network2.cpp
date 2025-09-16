#include <cstdlib>
#include <cstring>
#include <iostream>
#include <stdio.h>      // printf(), perror()
#include <stdlib.h>     // atoi()
#include <sys/socket.h> // socket(), connect(), send(), recv()
#include <unistd.h>     // close()
#include <arpa/inet.h>  // ntohs()
#include <netdb.h>      // gethostbyname(), struct hostent
#include <netinet/in.h> // struct sockaddr_in
#include <string.h>     // memcpy()
#include <string>
#include "fs_server.h"
#include "fs_client.h"
#include "helpers2.h"
#include <cassert>
#include <map>

// int valid_blocks[FS_DISKSIZE];
// boost::shared_mutex locks[FS_DISKSIZE];

int make_server_sockaddr(struct sockaddr_in *addr, int port) {
  // Step (1): specify socket family.
  // This is an internet socket.
  addr->sin_family = AF_INET;

  // Step (2): specify socket address (hostname).
  // The socket will be a server, so it will only be listening.
  // Let the OS map it to the correct address.
  addr->sin_addr.s_addr = INADDR_ANY;

  // Step (3): Set the port value.
  // If port is 0, the OS will choose the port for us.
  // Use htons to convert from local byte order to network byte order.
  addr->sin_port = htons(port);

  return 0;
}

/**
 * Make a client sockaddr given a remote hostname and port.
 * Parameters:
 *		addr: 		The sockaddr to modify (this is a C-style function).
 *		hostname: 	The hostname of the remote host to connect to.
 *		port: 		The port to use to connect to the remote hostname.
 * Returns:
 *		0 on success, -1 on failure.
 * Example:
 *		struct sockaddr_in client;
 *		int err = make_client_sockaddr(&client, "141.88.27.42", 8888);
 */
int make_client_sockaddr(struct sockaddr_in *addr, const char *hostname, int port) {
  // Step (1): specify socket family.
  // This is an internet socket.
  addr->sin_family = AF_INET;

  // Step (2): specify socket address (hostname).
  // The socket will be a client, so call this unix helper function
  // to convert a hostname string to a useable `hostent` struct.
  struct hostent *host = gethostbyname(hostname);
  if (host == NULL) {
    fprintf(stderr, "%s: unknown host\n", hostname);
    return -1;
  }
  memcpy(&addr->sin_addr, host->h_addr, host->h_length);

  // Step (3): Set the port value.
  // Use htons to convert from local byte order to network byte order.
  addr->sin_port = htons(port);

  return 0;
}

/**
 * Return the port number assigned to a socket.
 *
 * Parameters:
 * 		sockfd:	File descriptor of a socket
 *
 * Returns:
 *		The port number of the socket, or -1 on failure.
 */
int get_port_number(int sockfd) {
  struct sockaddr_in addr;
  socklen_t length = sizeof(addr);
  if (getsockname(sockfd, (struct sockaddr *) &addr, &length) == -1) {
    perror("Error getting port of socket");
    return -1;
  }
  // Use ntohs to convert from network byte order to host byte order.
  return ntohs(addr.sin_port);
}

int send_message(const char *hostname, int port, const char *message) {
  const size_t message_len = strlen(message);
  // if (message_len > MAX_MESSAGE_SIZE) {
  //   perror("Error: Message exceeds maximum length\n");
  //   return -1;
  // }

  // (1) Create a socket
  int sockfd = socket(AF_INET, SOCK_STREAM, IPPROTO_IP);

  // (2) Create a sockaddr_in to specify remote host and port
  struct sockaddr_in addr;
  if (make_client_sockaddr(&addr, hostname, port) == -1) {
    return -1;
  }

  // (3) Connect to remote server
  if (connect(sockfd, (struct sockaddr *)&addr, sizeof(addr)) == -1) {
    perror("Error connecting stream socket");
    return -1;
  }

  // (4) Send message to remote server
  // Call send() enough times to send all the data
  ssize_t sent = 0;
  do {
    const ssize_t n = send(sockfd, message + sent, message_len - sent, 0);
    if (n == -1) {
      perror("Error sending on stream socket");
      return -1;
    }
    sent += n;
  } while (sent < message_len);

  // (5) Close connection
  close(sockfd);

  return 0;
}



// type: 'd' == directory, 'f' == file
// returns 0 on success, -1 on failure
int server_create(std::string user, std::string path, char type) {
	// get path vector
  std::vector<std::string> path_vec = get_pathname_vector(path);
  if (path_vec.size() == 0) {
    return -1;
  }

  // confirm created file/directory is valid
  if (path_vec.back().length() >= FS_MAXFILENAME + 1) {
    return -1;
  }
  
  // int valid_not_full = 0;
  // for (int i = 0; i < FS_DISKSIZE; ++i){
  //   if (valid_blocks[i] == 0){
  //     valid_not_full = 1;
  //   }
  // }
  // if (!valid_not_full){
  //   return -1;
  // }

  // check if the path exists
  fs_direntry dir_arr[8] = {0};
  int entry = -1;
  boost::unique_lock<boost::shared_mutex> parent_lock;
  fs_inode parent_inode;
  // if creating something in the root
  if (int(path_vec.size()) - 2 < 0) {
    boost::unique_lock<boost::shared_mutex> temp(locks[0]);
    entry = 0;
    parent_lock.swap(temp);
    disk_readblock(entry, &parent_inode);
    if (entry != 0 && parent_inode.owner != user) {
      return -1;
    }
  }
  else {
    // the inode before the parent holds shared lock
    boost::shared_lock<boost::shared_mutex> temp;
    entry = get_inode_block1(user, path_vec, int(path_vec.size() - 2), temp, dir_arr);
    if (entry == -1) {
      return -1;
    }
    fs_inode inode;
    disk_readblock(entry, &inode);
    if (entry != 0 && inode.owner != user) {
      return -1;
    }

    // get unique lock for parent
    // entry = get_inode_block(path_vec[int(path_vec.size()) - 2], inode, dir_arr);
    std::vector<int> z = find_direntry(path_vec[int(path_vec.size()) - 2], inode, dir_arr);
    if (z[0] == -1) {
      // parent not found
      return -1;
    }
    entry = dir_arr[z[2]].inode_block;
    boost::unique_lock<boost::shared_mutex> temp_parent_lock(locks[entry]);
    parent_lock.swap(temp_parent_lock);
    disk_readblock(entry, &parent_inode);
    if (parent_inode.type == 'f' || (entry != 0 && parent_inode.owner != user)) {
      return -1;
    }
  }

  // void *curr_inode_ptr;
	// disk_readblock(entry, &parent_inode);
  // if (parent_inode.type == 'f' || (parent_inode.owner != user)) {
  //   return -1;
  // }
  // fs_inode parent_inode = *reinterpret_cast<fs_inode*>(curr_inode_ptr);

  // if entry being created already exists, return
  // curr is the parent directory of the leaf inode
	// int entry1 = get_inode_block(path_vec.back(), parent_inode, dir_arr);
  std::vector<int> z = find_direntry(path_vec.back(), parent_inode, dir_arr);
  if (z[0] != -1) {
    // leaf file/dir should not be found
    return -1;
  }

  // if no blocks/all full and directory has no space return error
  if (z[1] == -1 && z[2] == -1 && parent_inode.size == FS_MAXFILEBLOCKS) {
    return -1;
  }

	// create new inode
	fs_inode new_inode{};
	new_inode.type = type;
	strcpy(new_inode.owner, user.c_str());

  fs_direntry direntry;
  std::strcpy(direntry.name, path_vec.back().c_str());

  // adding new inode to available space
  // lock
  int free_block = 0;
  boost::unique_lock<boost::shared_mutex> valid_guard(valid_lock);
  {
    // boost::unique_lock<boost::shared_mutex> valid_guard(valid_lock);
    for (int i = 0; i < FS_DISKSIZE; ++i){
      if (valid_blocks[i] == 0){
        // found empty block
        free_block = i;
        valid_blocks[i] = 1;
        disk_writeblock(i, &new_inode);
        direntry.inode_block = i;
        break;
      }
    }
    if (!free_block) {
      // what if no valid block found
      return -1;
    }
  }

  // if no blocks/all full and directory has space, create a new block
	if (z[1] == -1 && z[2] == -1){
    // boost::unique_lock<boost::shared_mutex> valid_guard(valid_lock);
    fs_direntry dir_arr1[8] = {{""}, 0};
    dir_arr1[0] = direntry;
    int is_found = 0;
    for (int i = 0; i < FS_DISKSIZE; ++i){
      if (valid_blocks[i] == 0){
        is_found = i;
        valid_blocks[i] = 1;
        disk_writeblock(i, dir_arr1);
        parent_inode.blocks[parent_inode.size++] = i;
        break;
      }
    }
    if (!is_found && free_block != 0) {
      valid_blocks[free_block] = 0;
      return -1;
    }
    
    disk_writeblock(entry, &parent_inode);
	}
  // add direntry if exists
	else {
    dir_arr[z[2]] = direntry;
    disk_writeblock(z[1], dir_arr);
	}

  return 0;
}

// type: 'd' == directory, 'f' == file
// returns 0 on success, -1 on failure
std::pair<std::unique_ptr<char[]>, int> server_read(std::string user, std::string path, int offset) {
	// char* read_data = new char[FS_BLOCKSIZE];
  std::unique_ptr<char[]> read_data(nullptr);
  std::pair<std::unique_ptr<char[]>, int> response = std::make_pair(nullptr, -1);
  fs_direntry dir_arr[8] = {{""}, 0};

	if (offset >= FS_MAXFILEBLOCKS || offset < 0){
    return response;
  }

  // get path vector
  std::vector<std::string> path_vec = get_pathname_vector(path);
  if (path_vec.size() == 0) {
    return response;
  }

  // confirm path vector is valid
  if (path_vec.back().length() >= FS_MAXFILENAME + 1) {
    return response;
  }
  // just use the entry to read you dont have to do this

  boost::shared_lock<boost::shared_mutex> read_lock;
  // int entry = get_inode_block1(path_vec, int(path_vec.size() - 1), curr_inode);
  int entry = get_inode_block1(user, path_vec, int(path_vec.size()), read_lock, dir_arr);
  if (entry == -1) {
    return response;
  }

  // boost::shared_lock<boost::shared_mutex> inode_lock(locks[entry]);
  // locks[entry].lock_shared();

	// want ot call for like a few min
	// check piazza post about situation for when read data is empty
	// if curr_inode.size = 0 do we return -1?
  // void *curr_inode_ptr;
  fs_inode curr_inode;
	disk_readblock(entry, &curr_inode);
	if (curr_inode.type == 'd' || (entry != 0 && curr_inode.owner != user)) {
		return response;
	}

  // if file is empty in this offset
  if (curr_inode.blocks[offset] == 0) {
    return response;
  }

	char block_data[FS_BLOCKSIZE];
	// how do we know which direntry to select at this offset? (0-7)
	disk_readblock(curr_inode.blocks[offset], block_data);

  // std::memcpy(read_data, block_data, FS_BLOCKSIZE);
	// read_data += std::string(block_data, FS_BLOCKSIZE);
  // inode_lock.unlock();
  // locks[entry].unlock_shared();
  read_data.reset(new char[FS_BLOCKSIZE]);
  std::memcpy(read_data.get(), block_data, FS_BLOCKSIZE);
  response = std::make_pair(std::move(read_data), 0);
	return response;
}

// type: 'd' == directory, 'f' == file--
// returns 0 on success, -1 on failure
int server_write(std::string user, std::string path, char data[512], int offset) {
  fs_direntry dir_arr[8] = {{""}, 0};
  if (offset >= FS_MAXFILEBLOCKS || offset < 0){
    return -1;
  }
 
  // get path vector
  std::vector<std::string> path_vec = get_pathname_vector(path);
  if (path_vec.size() == 0) {
    return -1;
  }

  // confirm path vector is valid
  if (path_vec.back().length() >= FS_MAXFILENAME + 1) {
    return -1;
  }

  // confirm path exists
  // boost::unique_lock<boost::shared_mutex> write_lock;
  // int entry = get_inode_block1(path_vec, int(path_vec.size()), write_lock);
  // if (entry == -1) {
  //   return -1;
  // }

  int entry = -1;
  boost::unique_lock<boost::shared_mutex> parent_lock;
  // if creating something in the root
  // if (path_vec.size() - 2 < 0) {
  //   entry = 0;
  //   boost::unique_lock<boost::shared_mutex> temp(locks[0]);
  //   parent_lock.swap(temp);
  // }
  // else {
    
  {
    // inode before parent holds shared lock
    boost::shared_lock<boost::shared_mutex> temp;
    entry = get_inode_block1(user, path_vec, int(path_vec.size() - 1), temp, dir_arr);
    if (entry == -1) {
      return -1;
    }
    fs_inode inode;
    disk_readblock(entry, &inode);
    if (entry != 0 && inode.owner != user) {
      return -1;
    }

    // get unique lock for parent
    // entry = get_inode_block(path_vec[path_vec.size() - 1], inode, dir_arr);
    std::vector<int> z = find_direntry(path_vec[path_vec.size() - 1], inode, dir_arr);
    if (z[0] == -1) {
      // leaf directory/file to write to not found
      return -1;
    }
    entry = dir_arr[z[2]].inode_block;
    boost::unique_lock<boost::shared_mutex> temp_parent_lock(locks[entry]);
    parent_lock.swap(temp_parent_lock);
  }
  // }


  fs_inode curr_inode;
	disk_readblock(entry, &curr_inode);
  if (curr_inode.type == 'd' || (entry != 0 && curr_inode.owner != user)) {
    return -1;
  }

  // checking behind the offset
  if (offset != 0 && curr_inode.blocks[offset - 1] == 0){
    return -1;
  }

  // if we trying to create another block when the file is full, return error
  if (curr_inode.size >= FS_MAXFILEBLOCKS && curr_inode.blocks[offset] == 0) {
    return -1;
  }
  
  // create a new data block at empty offset
  int free_block = 0;
  if (curr_inode.blocks[offset] == 0) {
    boost::unique_lock<boost::shared_mutex> valid_guard(valid_lock);
    for (int i = 0; i < FS_DISKSIZE; ++i) {
      if (!valid_blocks[i]) {
        free_block = i;
        curr_inode.blocks[curr_inode.size++] = i;
        valid_blocks[i] = 1; // mark block as used
        break;
      }
	  }
    if (!free_block) {
      return -1;
    }
  }


	disk_writeblock(curr_inode.blocks[offset], data);
  if (free_block) {
    disk_writeblock(entry, &curr_inode);
  }

  return 0;
}

// type: 'd' == directory, 'f' == file
// returns 0 on success, -1 on failure
int server_delete(std::string user, std::string path){
  fs_direntry dir_arr[8] = {{""}, 0};
	// get path vector
  std::vector<std::string> path_vec = get_pathname_vector(path);

  // confirm created file/directory is valid
  if (path_vec.back().length() >= FS_MAXFILENAME + 1) {
    return -1;
  }

  int entry = -1;
  // HOH up to parent
  
  boost::unique_lock<boost::shared_mutex> parent_lock;
  fs_inode parent_dir;
  fs_inode curr_inode;
  std::vector<int> z = {-1, -1, -1};
  int parent_block;

  if (path_vec.size() == 0) {
    // cant delete root
    return -1;
  }
  // if file resides in root, no need to HOH lock
  else if (path_vec.size() == 1) {
    parent_block = 0;
    boost::unique_lock<boost::shared_mutex> temp(locks[0]);
    parent_lock.swap(temp);
    disk_readblock(0, &parent_dir);
  }
  // HOH lock up to the parent
  else {
    boost::shared_lock<boost::shared_mutex> temp;
    entry = get_inode_block1(user, path_vec, int(path_vec.size() - 2), temp, dir_arr);
    if (entry == -1) {
      return -1;
    }
    fs_inode temp_inode;
    disk_readblock(entry, &temp_inode);
    if (entry != 0 && temp_inode.owner != user) {
      return -1;
    }
    // getting a unique lock on the parent
    std::vector<int> temp_z = find_direntry(path_vec[path_vec.size() - 2], temp_inode, dir_arr);
    if (temp_z[0] == -1) {
      // parent is not found
      return -1;
    }
    parent_block = dir_arr[temp_z[2]].inode_block;
    boost::unique_lock<boost::shared_mutex> temp_parent_lock(locks[parent_block]);
    parent_lock.swap(temp_parent_lock);
    disk_readblock(parent_block, &parent_dir);
    if (parent_block != 0 && parent_dir.owner != user) {
      return -1;
    }
  }

  // getting a unique lock for the current file
  z = find_direntry(path_vec.back(), parent_dir, dir_arr);
  if (z[0] == -1) {
    return -1;
  }
  int curr_inode_block = dir_arr[z[2]].inode_block;
  int direntries_block = z[1];

  boost::unique_lock<boost::shared_mutex> curr_inode_lock(locks[curr_inode_block]);
  disk_readblock(curr_inode_block, &curr_inode);
  if (curr_inode_block != 0 && curr_inode.owner != user) {
    return -1;
  }

  // if not an empty directory, then return error
  if (curr_inode.type == 'd' && curr_inode.size != 0) {
    return -1;
  }
  
  std::vector<int> data_blocks;
  if (curr_inode.type == 'f') {
    // boost::unique_lock<boost::shared_mutex> valid_guard(valid_lock);
    for (int i = 0; i < curr_inode.size; ++i){
      data_blocks.push_back(curr_inode.blocks[i]);
      // valid_blocks[curr_inode.blocks[i]] = 0;
    }
  }

  dir_arr[z[2]].inode_block = 0;

  int dir_size = 0;
  for (int i = 0; i < 8; ++i){
    if (dir_arr[i].inode_block != 0){
      ++dir_size;
    }
  }
  boost::unique_lock<boost::shared_mutex> valid_guard(valid_lock);
  if (dir_size != 0){
    // update direntries array
    disk_writeblock(z[1], dir_arr);
  }

  // if (dir_size == 0){
  else {
    // shifting parent blocks back by 1
    int q = 0;
    for (int i = 0; i < parent_dir.size; ++i){
      if (parent_dir.blocks[i] == z[1]){
        q = 1;
      }
      if (i == parent_dir.size - 1 && q == 1){
        parent_dir.blocks[i] = 0;
      }
      else {
        parent_dir.blocks[i] = parent_dir.blocks[i + q];
      }
    }
    --parent_dir.size;
    disk_writeblock(parent_block, &parent_dir);

    // boost::unique_lock<boost::shared_mutex> valid_guard(valid_lock);
    valid_blocks[direntries_block] = 0;
  }
  
  // boost::unique_lock<boost::shared_mutex> valid_guard(valid_lock);
  valid_blocks[curr_inode_block] = 0;
  for (int i = 0; i < data_blocks.size(); i++) {
    valid_blocks[data_blocks[i]] = 0;
  }

  return 0;
}


// error check maxlen username, etc for parser
// returns a pair of <string, int> int == 0 on success, -1 on failure
std::tuple<std::string, int, int, std::unique_ptr<char[]>> parser(int sock1){
  int upper_bound = FS_MAXUSERNAME + FS_MAXPATHNAME + 3; // SHOULD FS_BLOCKSIZE NOT BE 512? (bytes)
  std::string message = "";
  std::tuple<std::string, int, int, std::unique_ptr<char[]>> response = std::tuple(message, -1, 0, nullptr);
  char buffer[FS_BLOCKSIZE] = {0};
  ssize_t bytes_recieved;
  int null_found = 0;
  do {
    bytes_recieved = recv(sock1, buffer, 1, 0);

    message += std::string(buffer, bytes_recieved);
    if (buffer[0] == '\0') {
      null_found = 1;
    }
  } while (buffer[0] != '\0' && int(message.length()) <= upper_bound); // wait for null

  // first test parsing in debugger
  // traverse file system after
  // upper bound length is write
  
  if (sizeof(message) <= 0 || int(message.length()) > upper_bound || !null_found) {
    // close(sock1);
    return response;
  }

  std::istringstream ss(message);
  std::string request_type = "";
  ss >> request_type;
	std::string username = "";
	std::string pathname = "";

  if (request_type == "FS_CREATE"){
    char type;
    ss >> username >> pathname >> type;

    // do checks and send response
    if (username.empty() || pathname.empty() || (type != 'f' && type != 'd')){
      return response;
    }
    if (username.length() > FS_MAXUSERNAME || pathname.length() > FS_MAXPATHNAME){
      return response;
    }
    if (pathname[0] != '/' || pathname.back() == '/'){
      return response;
    }

    std::stringstream response_ss;
    response_ss << request_type << " " << username << " " << pathname << " " << type;
    response_ss.put('\0');
    std::string response_str = response_ss.str();
    if (response_str != message){
      return response;
    }

    int status = server_create(username, pathname, type);
    if (status == -1) {
      return response;
      // return nullptr;
    }
    // response = std::make_pair(message, 0);
    response = std::tuple(message, 0, 0, nullptr);
    return response;
    // return message;
  }

  else if (request_type == "FS_READBLOCK") {
    int block = -1;
    ss >> username >> pathname >> block;
    
    if (username.empty() || pathname.empty() || block < 0){
      return response;
    }
    if (username.length() > FS_MAXUSERNAME || pathname.length() > FS_MAXPATHNAME){
      return response;
    }
    if (pathname[0] != '/' || pathname.back() == '/'){
      return response;
    }

    std::stringstream response_ss;
    response_ss << request_type << " " << username << " " << pathname << " " << block;
    response_ss.put('\0');
    std::string response_str = response_ss.str();
    if (response_str != message){
      return response;
    }

    std::pair<std::unique_ptr<char[]>, int> status = server_read(username, pathname, block);
    if (status.second == -1){
      return response;
      // return nullptr;
    }
    // message += status.first;
    // response = std::make_pair(message, 0);

    response = std::tuple(message, 0, 1, std::move(status.first));
    return response;
    // return message;
  }

  else if (request_type == "FS_WRITEBLOCK") { 
    int block;
    ss >> username >> pathname >> block;

    if (username.empty() || pathname.empty() || block < 0){
      return response;
    }
    if (username.length() > FS_MAXUSERNAME || pathname.length() > FS_MAXPATHNAME){
      return response;
    }
    if (pathname[0] != '/' || pathname.back() == '/'){
      return response;
    }

    std::stringstream response_ss;
    response_ss << request_type << " " << username << " " << pathname << " " << block;
    response_ss.put('\0');
    std::string response_str = response_ss.str();
    if (response_str != message){
      return response;
    }

    char data[FS_BLOCKSIZE];
    std::string msg_received;
    // char* msg_received;
		ssize_t bytes_read = -1;
    bytes_read = recv(sock1, data, sizeof(data), MSG_WAITALL);
    if (bytes_read != 512){
      // error
        return response;
    }

    int status = server_write(username, pathname, data, block);
    if (status == -1) {
      return response;
    }

    response = std::tuple(message, 0, 0, nullptr);
    return response;
  }

  else if (request_type == "FS_DELETE"){
    ss >> username >> pathname;

    if (username.empty() || pathname.empty()){
      return response;
    }
    if (username.length() > FS_MAXUSERNAME || pathname.length() > FS_MAXPATHNAME){
      return response;
    }
    if (pathname[0] != '/' || pathname.back() == '/'){
      return response;
    }

    std::stringstream response_ss;
    response_ss << request_type << " " << username << " " << pathname;
    // response_ss.put('\0');
    std::string response_str = response_ss.str();
    if (response_str != message){
      return response;
    }
    
    int status = server_delete(username, pathname);
    if (status == -1) {
      return response;
    }
    response = std::tuple(message, 0, 0, nullptr);
    return response;
  }
  else {
    return response;
  }
  return response;
}


int main(int argc, char* argv[]){
  valid_blocks[0] = 1;
  fs_inode root_inode;
  disk_readblock(0, &root_inode);
  init_valid_blocks(root_inode);
  int port2 = 0;
  if (argc == 1){
    // do nothing (for error check)
  }
  else if (argc == 2){
    port2 = atoi(argv[1]);
  }
  else {
    return 1;
  }

  // std::cout << "port " << port2 << std::endl;
  int server_socket = socket(AF_INET, SOCK_STREAM, 0);
  if (server_socket == -1) {
    // std::cout << "server socket fail\n";
    // error
    return 1;
  }

  int reuse = 1;
  if (setsockopt(server_socket, SOL_SOCKET, SO_REUSEADDR, &reuse, sizeof(reuse)) == -1) {
    // std::cout << "server sockopt fail\n";
    close(server_socket);
    return 1;
  }

  struct sockaddr_in addr;
  if (make_server_sockaddr(&addr, port2) == -1){
    // std::cout << "server sockaddr fail\n";
    close(server_socket);
    return 1;
  }

	if (bind(server_socket, reinterpret_cast<sockaddr*>(&addr), sizeof(addr)) == -1) {
    // std::cout << "server bind fail\n";
		close(server_socket);
		return 1;
	}

  if (listen(server_socket, 30) == -1){
    // std::cout << "server listen fail\n";
    close(server_socket);
    return 1;
  }

  int port1 = get_port_number(server_socket);
  print_port(port1);

  while (true) {
    int client_socket = accept(server_socket, nullptr, nullptr);
    if (client_socket == -1){
      // std::cerr << "error: could not accept connection" << std::endl;
      continue;
    }
    boost::thread t([client_socket]() {
      std::tuple<std::string, int, int, std::unique_ptr<char[]>> response = parser(client_socket);
      if (std::get<1>(response) == 0) {
        const char* message = std::get<0>(response).c_str();
        size_t message_len = std::get<0>(response).size();
        // const char* message2 = std::get<3>(response);
        std::unique_ptr<char[]>& message2 = std::get<3>(response);
        size_t message_len2 = FS_BLOCKSIZE;
        ssize_t sent = 0;
        do {
          ssize_t n = send(client_socket, message + sent, message_len - sent, MSG_NOSIGNAL);
          if (n == -1) {
            break;
          }
          sent += n;
        } while (sent < message_len);
        if (std::get<2>(response) == 1){
          sent = 0;
          do {
            ssize_t n = send(client_socket, message2.get() + sent, message_len2 - sent, MSG_NOSIGNAL);
            if (n == -1) {
              break;
            }
            sent += n;
          } while (sent < message_len2);
        }
        // if (read) {
        //   do {
        //     ssize_t n = send(client_socket, message + sent, message_len - sent, MSG_NOSIGNAL);
        //     if (n == -1) {
        //       break;
        //     }
        //     sent += n;
        //   } while (sent < message_len);
        // }
      }
      close(client_socket);
    });
    t.detach();
  }
  return 0;
}