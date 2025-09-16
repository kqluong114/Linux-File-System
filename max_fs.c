// #include <iostream>
// #include <cassert>
// #include <cstdlib>
// #include "fs_client.h"

// void create_file_tree(std::string path_name, std::string dir1, std::string dir2, int curr_iter, int max_iter) {
// 	if (curr_iter == max_iter) {
// 		return;
// 	}
// 	std::string temp_str1 = path_name + dir1;
// 	std::string temp_str2 = path_name + dir2;
// 	fs_create("user1", temp_str1.c_str(), 'd');
// 	fs_create("user1", temp_str2.c_str(), 'd');
// 	create_file_tree(temp_str1, dir1, dir2, curr_iter + 1, max_iter);
// 	create_file_tree(temp_str2, dir1, dir2, curr_iter + 1, max_iter);
// }

// int main(int argc, char *argv[]) {
// 	char *server;
// 	int server_port;

// 	const char *writedata = "We hold these truths to be self-evident, that all men are created equal, that they are endowed by their Creator with certain unalienable Rights, that among these are Life, Liberty and the pursuit of Happiness. -- That to secure these rights, Governments are instituted among Men, deriving their just powers from the consent of the governed, -- That whenever any Form of Government becomes destructive of these ends, it is the Right of the People to alter or to abolish it, and to institute new Government, laying its foundation on such principles and organizing its powers in such form, as to them shall seem most likely to effect their Safety and Happiness.";
// 	// const char *writedata = "We.";
// 	const char *writedata2 = "I hold these truths to be self-evident, that all men are created equal, that they are endowed by their Creator with certain unalienable Rights, that among these are Life, Liberty and the pursuit of Happiness. -- That to secure these rights, Governments are instituted among Men, deriving their just powers from the consent of the governed, -- That whenever any Form of Government becomes destructive of these ends, it is the Right of the People to alter or to abolish it, and to institute new Government, laying its foundation on such principles and organizing its powers in such form, as to them shall seem most likely to effect their Safety and Happiness.";

// 	char readdata[FS_BLOCKSIZE];
// 	int status;

// 	server = argv[1];
// 	server_port = atoi(argv[2]);

// 	fs_clientinit(server, server_port);
// 	fs_create("user1", "/tree1", 'd');
// 	create_file_tree("/tree1", "/b1", "/b2", 0, 11);
// }