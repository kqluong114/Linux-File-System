#include "helpers2.h"

int valid_blocks[FS_DISKSIZE];
boost::shared_mutex locks[FS_DISKSIZE];
boost::shared_mutex valid_lock;

// returns pair of (block_idx, direntry_idx) of direntry with specified name
// return vector of (is_found, block_idx, direntry_idx)
std::vector<int> find_direntry(std::string name, fs_inode inode, fs_direntry direntries_arr[]) {
  // boost::shared_lock<boost::shared_mutex> inode_lock(locks[]);
  // 0 = found(0)/not found(-1), 1 = direntries block, 2 = idx in direntries
  std::vector<int> not_found_response = {-1, -1, -1};
  if (inode.type != 'd') {
    return not_found_response;  
  }
  std::vector<int> found_response;
  int free_found = 0;
  // looping through blocks in inode
  for (int i = 0; i < int(inode.size); i++) {
    fs_direntry direntries[8] = {{""}, 0};
    int block_idx = inode.blocks[i];
		disk_readblock(block_idx, direntries);
    for (int j = 0; j < 8; j++) {
      // record only first instance of free block
      if (direntries[j].inode_block == 0 && !free_found) {
        free_found = 1;
        std::copy(direntries, std::end(direntries), direntries_arr);
        // not_found_response = {-1, block_idx, j, 0};
        not_found_response = {-1, block_idx, j};
        // not not_found_response[]
      }
      // if name is found, then return the name
      else if (strcmp(direntries[j].name, name.c_str()) == 0 && direntries[j].inode_block != 0) {
        std::copy(direntries, std::end(direntries), direntries_arr);
        // found_response = {0, block_idx, j, 0};
        found_response = {0, block_idx, j};
        return found_response;
      }
    }


    // if (name == "") {
    //   // in the block, loop through each entry
    //   for (int j = 0; j < 8; j++) {
    //     // if an empty entry is found
    //     if (direntries[j].inode_block == 0) {
    //       // copying block into array passed in
    //       for (int k = 0; k < 8; k++) {
    //         direntries_arr[k] = direntries[k];
    //       }
    //       return std::make_pair(block_idx, j);
    //     }
    //   }
    // }
    // else {
    //   // in the block, loop through each entry
    //   for (int j = 0; j < 8; j++) {
    //     // if the name is found
    //     if (strcmp(direntries[j].name, name.c_str()) == 0) {
    //       // copying current array into array passed in
    //       for (int k = 0; k < 8; k++) {
    //         direntries_arr[k] = direntries[k];
    //       }
    //       return std::make_pair(block_idx, j);
    //     }
    //   }
    // }
  }
  // return -1;
  // return std::make_pair(-1, -1);
  return not_found_response;
}

// // returns inode_block with name in an inode and returns (block idx, direntry idx)
// int get_inode_block(std::string name, fs_inode curr_inode,fs_direntry direntries_arr[]) {
//   // fs_direntry direntries_arr[8];
//   std::pair<int, int> p = find_direntry(name, curr_inode, direntries_arr);
//   if (p != std::make_pair(-1, -1)) {
//     // fs_direntry *direntries = static_cast<fs_direntry*>(direntries_ptr);
//     return direntries_arr[p.second].inode_block;
//     // return block_arr[p.first].direntries[p.second].inode_block;
//   }
//   return -1;
//   // return std::make_pair(-1, -1);
// }

// returns -1 on failure and inode_block on success
int get_inode_block1(std::string user, std::vector<std::string> path_vec, int size, boost::shared_lock<boost::shared_mutex> &lock, fs_direntry direntries_arr[]) {
  if (size > int(path_vec.size())) {
    return -1;
  }
  lock = boost::shared_lock<boost::shared_mutex>(locks[0]);
  if (size == 0) {
    return 0;
  }
  fs_inode curr_inode;
  disk_readblock(0, &curr_inode);
  int entry = -1;
  for (int i = 0; i < size; i++){
    std::vector<int> response = find_direntry(path_vec[i], curr_inode, direntries_arr);
    // not found, return -1
    if (response[0] == -1) {
      return -1;
    }
    entry = direntries_arr[response[2]].inode_block;


    // entry = get_inode_block(path_vec[i], curr_inode, direntries_arr);
    boost::shared_lock<boost::shared_mutex> next_lock(locks[entry]);
    lock.swap(next_lock);
  
    // // if intermediate directory not found, return error
    // if (entry == -1) {
    //   return -1;
    // }

    if (i != size - 1) {
      disk_readblock(entry, &curr_inode);
      if (curr_inode.owner != user) {
        return -1;
      }
    }
  }
  return entry;
}

void init_helper(fs_direntry direntries[]) {
  // base case
  int inode_block = direntries[0].inode_block;
  if (inode_block == 0) {
    return;
  }
  // loop through all direntries in array
  for (int i = 0; i < 8; i++) {
    fs_inode inode;
    inode_block = direntries[i].inode_block;
    if (inode_block == 0) {
      continue;
    }
    valid_blocks[inode_block] = 1;
    disk_readblock(inode_block, &inode);
    init_valid_blocks(inode);
  }
}

// initialize valid_blocks
void init_valid_blocks(fs_inode curr_inode){
  // base case
  if (curr_inode.size == 0) {
    return;
  }
  // loop through all direntry array blocks in inode
  for(int i = 0; i < curr_inode.size; i++) {
    int direntries_block = curr_inode.blocks[i];
    if (direntries_block == 0) {
      return;
    }
    valid_blocks[direntries_block] = 1;
    if (curr_inode.type == 'd') {
      fs_direntry direntries[8];
      disk_readblock(direntries_block, direntries);
      init_helper(direntries);
    }
  }
}




// in kinda determined to make this work recursion is kinda epic sometimes
// are you planning on trying to have it working tn

// also i wrote up read and write, they seemed too easy though
// makes me think that i missed something lol


// EFFEFTS: Returns true if both strings are equal
bool str_equal(const std::string& a, const std::string& b){
	return a == b ? true : false;
}

// // EFFECTS: Given a pathname, returns the last directory or file
// // EXAMPLE: Given a/b/c/d, return d
// std::string truncate_pathname(const std::string& pathname){
// 	size_t pos = pathname.find_last_of('/');
//     if (pos != std::string::npos) {
//         return pathname.substr(pos + 1);
//     }
//     return pathname; // If no '/' found, return the whole pathname
// }

// // EFFECTS: Given a pathname, returns the inode block number
// uint32_t pathname_to_inode_block(const std::string& pathname) {
//   // implememt this later
//   assert(false);
//   return 0;
// }


// EFFECTS: Given /a/b/c/d, returns ["a", "b", "c", "d"]
std::vector<std::string> get_pathname_vector(const std::string& pathname) {
  std::vector<std::string> components;
  std::stringstream ss(pathname);
  std::string component;
  while (std::getline(ss, component, '/')) {
    if (!component.empty()) {
      components.push_back(component);
    }
  }
  return components;
}



// EFFECTS: Given a pathname, returns if it contains no files or sub-directories
// bool contains_nothing(const std::string& pathname){

// }

// // EFFECTS: Returns file entry index given the inode
// uint32_t find_file_entry_idx(const fs_inode& inode, const std::string& pathname){
// 	uint32_t temp = 0;
// 	bool found_flag = false;
// 	for (uint32_t i = 0; i < inode.size; ++i){
// 		fs_direntry entry;
// 		disk_readblock(inode.blocks[i], &entry);
// 		for (uint32_t j = 0; j < FS_MAXFILEBLOCKS; ++j){
// 			// two "IF" statements for better debugging
// 			if(entry[j].inode_block != 0){
// 				if(str_equal(entry.name, truncate_pathname(pathname))){
// 					found_flag = true;
// 					temp = j + i * FS_MAXFILEBLOCKS;
// 					break;
// 				}
// 			}
// 		}
// 		if(found_flag == true) break;
// 	}
// 	if(found_flag == false) assert(false);

	
// }

void pe(const fs_direntry entry_arr[]) {
	std::cout << "direntries: {";
	for (int i = 0; i < 8; i++) {
    if (entry_arr[i].inode_block == 0) {
      std::cout << "  0"; 
    }
    else {
      std::cout << entry_arr[i].name << " " << entry_arr[i].inode_block;
    }
		if (i != 7) {
			std::cout << ", ";
		}
	}
	std::cout << "}\n";
}

void pi(fs_inode inode) {
	std::cout << "inode: {\n";
	printf("  type: %c\n", inode.type);
	printf("  owner: %s\n", inode.owner);
	printf("  size: %d\n", inode.size);
	std::cout << "  blocks: {";
	for (int i = 0; i < inode.size; i++) {
		std::cout << inode.blocks[i];
		if (i != inode.size - 1) {
			std::cout << ", ";
		}
	}
	std::cout << "}\n";
	std::cout << "}\n";
}

// prints the block specified
// void pb(Block b) {
// 	printf("=====Print Block=====\n");
// 	printf("idx: %d\n", b.idx);
// 	printf("type: %c\n", b.type);
// 	pi(b.inode);
// 	printf("dir size: %d\n", b.dir_size);
// 	pe(b.direntries);
// 	printf("data:\n%s\n", b.data);
// }



