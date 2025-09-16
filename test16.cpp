#include <iostream>
#include <cassert>
#include <cstdlib>
#include "fs_client.h"

int main(int argc, char *argv[]) {
	char *server;
	int server_port;

	const char *writedata = "We hold these truths to be self-evident, that all men are created equal, that they are endowed by their Creator with certain unalienable Rights, that among these are Life, Liberty and the pursuit of Happiness. -- That to secure these rights, Governments are instituted among Men, deriving their just powers from the consent of the governed, -- That whenever any Form of Government becomes destructive of these ends, it is the Right of the People to alter or to abolish it, and to institute new Government, laying its foundation on such principles and organizing its powers in such form, as to them shall seem most likely to effect their Safety and Happiness.";
	// const char *writedata = "We.";

	char readdata[FS_BLOCKSIZE];
	int status;

	// if (argc != 3) {
	// 	std::cout << "error: usage: " << argv[0] << " <server> <serverPort>\n";
	// 	exit(1);
	// }
	server = argv[1];
	server_port = atoi(argv[2]);

	fs_clientinit(server, server_port);

	std::cout << "hello0\n";
	status = fs_create("user1", "/dir/a1", 'f');
	status = fs_create("user1", "/dir/a2", 'f');
	status = fs_create("user1", "/dir/a3", 'f');
	status = fs_create("user1", "/dir/a4", 'f');
	status = fs_create("user1", "/dir/a5", 'f');
	status = fs_create("user1", "/dir/a6", 'f');
	status = fs_create("user1", "/dir/a7", 'f');
	status = fs_create("user1", "/dir/a8", 'f');
	status = fs_create("user1", "/dir/a9", 'f');
	status = fs_create("user1", "/dir/a10", 'f');
	status = fs_create("user1", "/dir/a11", 'f');

	status = fs_delete("user1", "/dir/512");
	status = fs_delete("user1", "/dir/513");
	status = fs_delete("user1", "/dir/514");
	status = fs_delete("user1", "/dir/515");
	status = fs_delete("user1", "/dir/516");
	status = fs_delete("user1", "/dir/517");
	status = fs_delete("user1", "/dir/518");
	status = fs_delete("user1", "/dir/519");
	status = fs_delete("user1", "/dir/520");
	status = fs_delete("user1", "/dir/521");
	status = fs_delete("user1", "/dir/522");
	status = fs_delete("user1", "/dir/523");
	status = fs_delete("user1", "/dir/524");
	status = fs_delete("user1", "/dir/525");

	status = fs_create("user1", "/dir/b1", 'f');
	status = fs_create("user1", "/dir/b2", 'f');
	status = fs_create("user1", "/dir/b3", 'f');
	status = fs_create("user1", "/dir/b4", 'f');
	status = fs_create("user1", "/dir/b5", 'f');
	status = fs_create("user1", "/dir/b6", 'f');
	status = fs_create("user1", "/dir/b7", 'f');
	status = fs_create("user1", "/dir/b8", 'f');
	status = fs_create("user1", "/dir/b9", 'f');
	status = fs_create("user1", "/dir/b10", 'f');
	status = fs_create("user1", "/dir/b11", 'f');

	status = fs_delete("user1", "/dir/45");
	status = fs_delete("user1", "/dir/45");
	status = fs_delete("user1", "/dir/45");
	status = fs_delete("user1", "/dir/45");
	status = fs_delete("user1", "/dir/45");





	

}