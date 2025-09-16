#include <iostream>
#include <cassert>
#include <cstdlib>
#include "fs_client.h"

struct Thing {
	int bruh[10];
	char buffer[512];
};

// void helper(std::string "/", int num) {
	
// }

int main(int argc, char *argv[]) {
	char *server;
	int server_port;

	const char *writedata = "We hold these truths to be self-evident, that all men are created equal, that they are endowed by their Creator with certain unalienable Rights, that among these are Life, Liberty and the pursuit of Happiness. -- That to secure these rights, Governments are instituted among Men, deriving their just powers from the consent of the governed, -- That whenever any Form of Government becomes destructive of these ends, it is the Right of the People to alter or to abolish it, and to institute new Government, laying its foundation on such principles and organizing its powers in such form, as to them shall seem most likely to effect their Safety and Happiness.";
	// const char *writedata = "We.";

	char readdata[FS_BLOCKSIZE];
	int status;

	// if (argc != 3) {
	// 	exit(1);
	// }
	server = argv[1];
	server_port = atoi(argv[2]);

	fs_clientinit(server, server_port);

	status = fs_delete("user1", "/program1");
	status = fs_delete("user1", "/program1");
	status = fs_delete("user1", "/program2");
	status = fs_delete("user1", "/program3");
	status = fs_delete("user1", "/program4");
	status = fs_delete("user1", "/program5");

	status = fs_delete("user1", "/dir1/dir4");
	status = fs_delete("user1", "/dir2/dir3");
	status = fs_delete("user1", "/dir3/dir2");
	status = fs_delete("user1", "/dir1");
	status = fs_delete("user1", "/dir2");
	status = fs_delete("user1", "/dir3");
	
	status = fs_delete("user1", "/dir12/file1");
	status = fs_delete("user1", "/dir12");
	status = fs_delete("user1", "/dir5dir5");
	status = fs_delete("user1", "/dir6dir5");
	status = fs_delete("user1", "/dir7dir5");
	status = fs_delete("user1", "/dir8dir5");
	status = fs_delete("user1", "program6");
	status = fs_delete("user1", "program1");
	status = fs_delete("user1", "/dir12/file1");
}