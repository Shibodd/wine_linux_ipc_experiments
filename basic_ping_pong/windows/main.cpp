#include <iostream>
#include <system_error>
#include <Windows.h>

#include <wlipc/common.hpp>


int main() {
  bool err = false;
  auto on_err = [&err](const char* msg) {
    std::cerr << msg << ": " << std::error_code(GetLastError(), std::system_category()).message() << std::endl;
    err = true;
  };

  HANDLE fh = CreateFile(R"(Z:\dev\shm\my_shm_region)", GENERIC_READ | GENERIC_WRITE, FILE_SHARE_READ | FILE_SHARE_WRITE, nullptr, OPEN_EXISTING, 0, nullptr);
  if (fh != NULL) {
    HANDLE fmh = CreateFileMapping(fh, nullptr, PAGE_READWRITE, 0, 0, nullptr);
    if (fmh != NULL) {
      LARGE_INTEGER size;
      if (GetFileSizeEx(fh, &size)) {
        void* data = MapViewOfFile(fmh, FILE_MAP_READ | FILE_MAP_WRITE, 0, 0, size.QuadPart);
        if (data != nullptr) {
          run_experiment(*(bool*)data, true);
          UnmapViewOfFile(data);
        } else {
          on_err("MapViewOfFile");
        }
      } else {
        on_err("GetFileSizeEx");
      }
      CloseHandle(fmh);
    } else {
      on_err("CreateFileMapping");
    }
    CloseHandle(fh);
  } else {
    on_err("CreateFile");
  }

  return err? 1 : 0;
}