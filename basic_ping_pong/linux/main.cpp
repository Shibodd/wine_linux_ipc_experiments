#include <csignal>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <sys/mman.h>
#include <fcntl.h>
#include <unistd.h>
#include <iostream>

#include <wlipc/common.hpp>

void cleanup_and_exit(bool err) {
  std::cerr << "exiting\n";
  shm_unlink("/my_shm_region");
  exit(err? 1 : 0);
}

int main() {
  bool err = false;
  int fd = shm_open("/my_shm_region", O_CREAT | O_EXCL | O_RDWR , S_IRUSR | S_IWUSR);

  if (fd >= 0) {
    if (ftruncate(fd, 1024) == 0) {
      if (signal(SIGINT, [](int) { cleanup_and_exit(false); }) != SIG_ERR) {
        void* addr = mmap(NULL, 1024, PROT_WRITE, MAP_SHARED, fd, 0);
        run_experiment(*(bool*)addr, false);
      } else {
        perror("signal");
        err = true;
      }
    } else {
      perror("ftruncate");
      err = true;
    }
  } else {
    perror("shm_open");
    err = true;
  }

  cleanup_and_exit(err);
}