CC=g++ -g -Wall -std=c++17 -Wno-deprecated-declarations -D_XOPEN_SOURCE

UNAME := $(shell uname -s)
ifeq ($(UNAME),Darwin)
    CC+=-D_XOPEN_SOURCE
    LIBFSCLIENT=libfs_client_macos.o
    LIBFSSERVER=libfs_server_macos.o
    BOOST_THREAD=boost_thread-mt
else
    LIBFSCLIENT=libfs_client.o
    LIBFSSERVER=libfs_server.o
    BOOST_THREAD=boost_thread
endif

# List of source files for your file server
FS_SOURCES= network2.cpp helpers2.cpp

# Generate the names of the file server's object files
FS_OBJS=${FS_SOURCES:.cpp=.o}

all: fs test1 test2 test3 test4 test5 test6 test7 test8 test9 test10 test11 test12 test13 test15 test16 test17 test18 test19

# Compile the file server and tag this compilation
#
# Remember to set the CPLUS_INCLUDE_PATH, LIBRARY_PATH, and LD_LIBRARY_PATH
# environment variables to include your Boost installation directory.
fs: ${FS_OBJS} ${LIBFSSERVER}
	./autotag.sh push
	${CC} -o $@ $^ -l${BOOST_THREAD} -lboost_system -pthread -ldl

# Compile a client program
test1: test1.cpp ${LIBFSCLIENT}
	${CC} -o $@ $^
test2: test2.cpp ${LIBFSCLIENT}
	${CC} -o $@ $^
test3: test3.cpp ${LIBFSCLIENT}
	${CC} -o $@ $^
test4: test4.cpp ${LIBFSCLIENT}
	${CC} -o $@ $^
test5: test5.cpp ${LIBFSCLIENT}
	${CC} -o $@ $^
test6: test6.cpp ${LIBFSCLIENT}
	${CC} -o $@ $^
test7: test7.cpp ${LIBFSCLIENT}
	${CC} -o $@ $^
test8: test8.cpp ${LIBFSCLIENT}
	${CC} -o $@ $^
test9: test9.cpp ${LIBFSCLIENT}
	${CC} -o $@ $^
test10: test10.cpp ${LIBFSCLIENT}
	${CC} -o $@ $^
test11: test11.cpp ${LIBFSCLIENT}
	${CC} -o $@ $^
test12: test12.cpp ${LIBFSCLIENT}
	${CC} -o $@ $^
test13: test13.cpp ${LIBFSCLIENT}
	${CC} -o $@ $^
test15: test15.cpp ${LIBFSCLIENT}
	${CC} -o $@ $^
# max_dir: max_dir.cpp ${LIBFSCLIENT}
# 	${CC} -o $@ $^
# max_fs: max_fs.cpp ${LIBFSCLIENT}
# 	${CC} -o $@ $^
test16: test16.cpp ${LIBFSCLIENT}
	${CC} -o $@ $^
test17: test17.cpp ${LIBFSCLIENT}
	${CC} -o $@ $^
test18: test18.cpp ${LIBFSCLIENT}
	${CC} -o $@ $^
test19: test19.cpp ${LIBFSCLIENT}
	${CC} -o $@ $^
# Generic rules for compiling a source file to an object file
%.o: %.cpp
	${CC} -c $<
%.o: %.cc
	${CC} -c $<

clean:
	rm -f ${FS_OBJS} fs test1 test2 test3 test4 test5 test6 test7 test8 test9 test10 test11 test12 test13 test15 test16 test17 test18 test19
