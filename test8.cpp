#include <iostream>
#include <cassert>
#include <cstdlib>
#include "fs_client.h"

int main(int argc, char *argv[]) {
	char *server;
	int server_port;

	const char *writedata = "We hold these truths to be self-evident, that all men are created equal, that they are endowed by their Creator with certain unalienable Rights, that among these are Life, Liberty and the pursuit of Happiness. -- That to secure these rights, Governments are instituted among Men, deriving their just powers from the consent of the governed, -- That whenever any Form of Government becomes destructive of these ends, it is the Right of the People to alter or to abolish it, and to institute new Government, laying its foundation on such principles and organizing its powers in such form, as to them shall seem most likely to effect their Safety and Happiness.";
	// const char *writedata = "We.";
	const char *writedata2 = "I hold these truths to be self-evident, that all men are created equal, that they are endowed by their Creator with certain unalienable Rights, that among these are Life, Liberty and the pursuit of Happiness. -- That to secure these rights, Governments are instituted among Men, deriving their just powers from the consent of the governed, -- That whenever any Form of Government becomes destructive of these ends, it is the Right of the People to alter or to abolish it, and to institute new Government, laying its foundation on such principles and organizing its powers in such form, as to them shall seem most likely to effect their Safety and Happiness.";

	char readdata[FS_BLOCKSIZE];
	int status;

	// if (argc != 3) {
	// 	std::cout << "error: usage: " << argv[0] << " <server> <serverPort>\n";
	// 	exit(1);
	// }
	server = argv[1];
	server_port = atoi(argv[2]);

	fs_clientinit(server, server_port);

	// std::cout << "hello0\n";
	status = fs_create("user1", "/dir", 'd');
	// std::cout << "hello1\n";
	// assert(!status);
	// std::cout << "hello2\n";

	// status = fs_create("user1", "/dir/hello/100", 'd');
	// assert(!status);

	status = fs_create("user1", "/dir/file", 'f');
	// assert(!status);
    status = fs_create("user1", "/dir/dir", 'd');
	// assert(!status);
    status = fs_create("user1", "/dir/dir/file", 'f');
	// assert(!status);
    status = fs_create("user1", "/dir/dir/dir", 'd');
	// assert(!status);
    status = fs_create("user1", "/dir/dir/file2", 'f');
	// assert(!status);
    status = fs_create("user1", "/dir/file1", 'f');
	// assert(!status);
	// std::cout << "hello3\n";

	status = fs_writeblock("user1", "/dir/file", 0, writedata);
	// std::cout << "hello4\n";
	// assert(!status);
	// std::cout << "hello5\n";

	status = fs_writeblock("user1", "/dir/file", 0, writedata);
	status = fs_writeblock("user1", "/dir/file", 0, writedata);
	status = fs_writeblock("user1", "/dir/file", 1, writedata);
	status = fs_writeblock("user1", "/dir/file", 0, writedata);
	status = fs_writeblock("user1", "/dir/file", 0, writedata);
	status = fs_writeblock("user1", "/dir/file", 1, writedata);
	status = fs_writeblock("user1", "/dir/file", 0, writedata);
	status = fs_writeblock("user1", "/dir/file", 2, writedata);
	status = fs_writeblock("user1", "/dir/file", 0, writedata);
	status = fs_writeblock("user1", "/dir/file", 3, writedata);
	status = fs_writeblock("user1", "/dir/file", 0, writedata);
	status = fs_writeblock("user1", "/dir/file", 4, writedata);
	status = fs_writeblock("user1", "/dir/file", 0, writedata);
	status = fs_writeblock("user1", "/dir/file", 5, writedata);
	status = fs_writeblock("user1", "/dir/file", 0, writedata);
	status = fs_writeblock("user1", "/dir/file", 6, writedata);
	status = fs_writeblock("user1", "/dir/file", 0, writedata);
	status = fs_writeblock("user1", "/dir/file", 7, writedata);
	status = fs_writeblock("user1", "/dir/file", 0, writedata);
	status = fs_writeblock("user1", "/dir/file", 8, writedata);
	status = fs_writeblock("user1", "/dir/file", 8, writedata);
	status = fs_writeblock("user1", "/dir/file", 9, writedata);

	status = fs_readblock("user1", "/dir/file", 0, readdata);
	status = fs_readblock("user1", "/dir/file", 1, readdata);
	status = fs_readblock("user1", "/dir/file", 2, readdata);
	status = fs_readblock("user1", "/dir/file", 3, readdata);
	status = fs_readblock("user1", "/dir/file", 4, readdata);
	status = fs_readblock("user1", "/dir/file", 5, readdata);
	status = fs_readblock("user1", "/dir/file", 5, readdata);
	status = fs_readblock("user1", "/dir/file", 6, readdata);
	status = fs_readblock("user1", "/dir/file", 7, readdata);
	status = fs_readblock("user1", "/dir/file", 8, readdata);
	status = fs_readblock("user1", "/dir/file", 9, readdata);
	status = fs_readblock("user1", "/dir/file", 0, readdata);
	status = fs_writeblock("user1", "/dir/file", 0, writedata2);
	status = fs_readblock("user1", "/dir/file", 0, readdata);

	status = fs_delete("user1", "/dir/file");
	status = fs_delete("user1", "/dir");



}