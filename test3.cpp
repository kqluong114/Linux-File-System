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
  
	server = argv[1];
	server_port = atoi(argv[2]);

	fs_clientinit(server, server_port);

	status = fs_create("user1", "/dir", 'd');
	// assert(!status);

	status = fs_create("user1", "/dir/hello/100", 'd');
	// assert(status == -1);

	status = fs_create("user1", "/dir/file", 'f');
	// assert(!status);

	status = fs_create("user2", "/dir/home", 'd');
	// assert(status == -1);

  status = fs_create("user1", "/dir/home/u", 'f');
	// assert(!status);

	status = fs_delete("user2", "/dir/home/u");
	// assert(status == -1);

  status = fs_delete("user1", "/dir/home/u");
	// assert(!status);

	status = fs_writeblock("user1", "/dir/file", 0, writedata);
	// assert(!status);

  status = fs_writeblock("user1", "/dir/file", 1, writedata);
	// assert(!status);

  status = fs_writeblock("user1", "/dir/file", 2, writedata);
	// assert(!status);

  status = fs_writeblock("user2", "/dir/file", 0, writedata);
	// assert(status == -1);

  status = fs_writeblock("user2", "/dir/file", 3, writedata);
	// assert(status == -1);

  status = fs_writeblock("user1", "/dir/file", 3, writedata);
	// assert(!status);

	status = fs_readblock("user1", "/dir/file", 0, readdata);
	// assert(!status);

  status = fs_readblock("user2", "/dir/file", 0, readdata);
	// assert(status == -1);

	status = fs_delete("user2", "/dir/file");
	// assert(status == -1);

	status = fs_delete("user2", "/dir");
	// assert(status == -1);

  status = fs_delete("user1", "/dir/file");
	// assert(!status);

	status = fs_delete("user1", "/dir");
	// assert(!status);
}