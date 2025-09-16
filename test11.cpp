#include <iostream>
#include <cassert>
#include <cstdlib>
#include "fs_client.h"

// test more than 8 files to create
int main(int argc, char *argv[]) {
  char *server;
  int server_port;

  const char *writedata = "We hold these truths {pp}to be \0self-evident,\n that all men a/re\ created eq\tual, that they are endowed by their Creator with certain unalienable Rights, that among these are Life, Liberty and the pursuit of Happiness. -- That to secure these rights, Governments are instituted among Men, deriving their just powers from the consent of the governed, -- That whenever any Form of Government becomes destructive of these ends, it is the Right of the People to alter or to abolish it, and to institute new Government, laying its foundation on such principles and organizing its powers in such form, as to them shall seem most likely to effect their Safety and Happiness.";

  char readdata[FS_BLOCKSIZE];
  int status;
  server = argv[1];
  server_port = atoi(argv[2]);

  fs_clientinit(server, server_port);

  status = fs_create("user1", "/program1", 'f');
  status = fs_create("user1", "/program2", 'f');
  status = fs_create("user1", "/program3", 'f');
  status = fs_create("user1", "/program4", 'f');
  status = fs_create("user1", "/program5", 'f');
  // assert(!status);

  status = fs_create("user1", "/dir1", 'd');
  status = fs_create("user1", "/dir2", 'd');
  status = fs_create("user1", "/dir3", 'd');
  status = fs_create("user1", "/dir4", 'd');
  status = fs_create("user1", "/dir5", 'd');
  status = fs_create("user1", "/dir6", 'd');
  status = fs_create("user1", "/dir7", 'd');
  status = fs_create("user1", "/dir8", 'd');
  status = fs_create("user1", "/dir9", 'd');
  status = fs_create("user1", "/dir10", 'd');
  status = fs_create("user1", "/dir11", 'd');
  status = fs_create("user1", "/dir12", 'd');
	// assert(!status);

  status = fs_create("user1", "/dir1/dir4", 'd');
  status = fs_create("user1", "/dir2/dir3", 'd');
  status = fs_create("user1", "/dir3/dir2", 'd');
  status = fs_create("user1", "/dir4/dir1", 'd');
	// assert(!status);

  status = fs_create("user1", "/dir5/dir5", 'd');
  status = fs_create("user1", "/dir6/dir5", 'd');
  status = fs_create("user1", "/dir7/dir5", 'd');
  status = fs_create("user1", "/dir8/dir5", 'd');
	// assert(!status);

  status = fs_create("user1", "/dir5/dir5/file1", 'f');
  status = fs_create("user1", "/dir6/dir5/file1", 'f');
  status = fs_create("user1", "/dir7/dir5/file1", 'f');
  status = fs_create("user1", "/dir8/dir5/file1", 'f');
	// assert(!status);

  status = fs_create("user1", "/dir5dir5", 'f');
  status = fs_create("user1", "/dir6dir5", 'f');
  status = fs_create("user1", "/dir7dir5", 'f');
  status = fs_create("user1", "/dir8dir5", 'f');
	// assert(!status);

  status = fs_create("user1", "/dir9/file1", 'f');
  status = fs_create("user1", "/dir10/file1", 'f');
  status = fs_create("user1", "/dir11/file1", 'f');
  status = fs_create("user1", "/dir12/file1", 'f');
	// assert(!status);
}