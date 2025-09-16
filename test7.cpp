#include <iostream>
#include <cassert>
#include <cstdlib>
#include "fs_client.h"

// test more than 8 files to create
int main(int argc, char *argv[]) {
	char *server;
	int server_port;

	const char *writedata = "We hold these truths to be \0self-evident, that all men are created equal, that they are endowed by their Creator with certain unalienable Rights, that among these are Life, Liberty and the pursuit of Happiness. -- That to secure these rights, Governments are instituted among Men, deriving their just powers from the consent of the governed, -- That whenever any Form of Government becomes destructive of these ends, it is the Right of the People to alter or to abolish it, and to institute new Government, laying its foundation on such principles and organizing its powers in such form, as to them shall seem most likely to effect their Safety and Happiness.";

	char readdata[FS_BLOCKSIZE];
	int status;
	server = argv[1];
	server_port = atoi(argv[2]);

	fs_clientinit(server, server_port);

	status = fs_create("user1", "/e0", 'f');
	// assert(!status);

  status = fs_create("user2", "/e1", 'd');
	// assert(!status);

  status = fs_create("user1", "/e2", 'f');
	// assert(!status);

  status = fs_create("user2", "/e3", 'd');
	// assert(!status);

  status = fs_create("user1", "/e4", 'f');
	// assert(!status);

  status = fs_create("user2", "/e5", 'd');
	// assert(!status);

  status = fs_create("user1", "/e6", 'f');
	// assert(!status);

  status = fs_create("user2", "/e7", 'd');
	// assert(!status);

  status = fs_create("user1", "/e8", 'f');
	// assert(!status);

  status = fs_delete("user1", "/e8");
	// assert(!status);
  
  status = fs_delete("user2", "/e5");
	// assert(!status);

  status = fs_create("user1", "/e8", 'f');
	// assert(!status);

  status = fs_create("user2", "/e5", 'd');
	// assert(!status);

	status = fs_delete("user1", "/e0");
	// assert(!status);

  status = fs_create("user2", "/e5/e5", 'd');
	// assert(!status);

  status = fs_create("user2", "/e5/e5/e5", 'f');
	// assert(!status);
}