#include "fs_server.h"
#include <cassert>
#include <iostream>
#include <string>
#include <map>

std::vector<int> find_direntry(std::string name, fs_inode inode, fs_direntry direntries_arr[]);
int get_inode_block(std::string name, fs_inode inode, fs_direntry direntries_arr[]);
// int get_inode_block1(std::vector<std::string> path_vec, int size, fs_inode& curr_inode);
// int get_inode_block1(std::vector<std::string> path_vec, int size);
int get_inode_block1(std::string user, std::vector<std::string> path_vec, int size, boost::shared_lock<boost::shared_mutex> &lock, fs_direntry direntries_arr[]);
// uint32_t pathname_to_inode_block(const std::string& pathname);
// bool pathname_valid(const std::string& pathname);
// bool contains_nothing(const std::string& pathname);
std::vector<std::string> get_pathname_vector(const std::string& pathname);
// uint32_t find_file_entry_idx(const fs_inode& inode, const std::string& pathname);
void pe(const fs_direntry entry_arr[]);
void pi(fs_inode inode);
// void pb(Block b);
void init_valid_blocks(fs_inode curr_inode);
void init_helper(fs_direntry *direntries);


extern int valid_blocks[FS_DISKSIZE];
extern boost::shared_mutex locks[FS_DISKSIZE];
extern boost::shared_mutex valid_lock;
