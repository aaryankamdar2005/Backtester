#pragma once

#include <string>
#include <stdexcept>
#include <cstdint>

#ifdef _WIN32
#include <windows.h>
#else
#include <sys/mman.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>
#endif

class MmapReader {
public:
    MmapReader(const std::string& filepath) : filepath_(filepath), data_(nullptr), size_(0) {
        map_file();
    }

    ~MmapReader() {
        unmap_file();
    }

    // Disable copy
    MmapReader(const MmapReader&) = delete;
    MmapReader& operator=(const MmapReader&) = delete;

    const uint8_t* data() const { return static_cast<const uint8_t*>(data_); }
    size_t size() const { return size_; }

private:
    std::string filepath_;
    void* data_;
    size_t size_;

#ifdef _WIN32
    HANDLE hFile_ = INVALID_HANDLE_VALUE;
    HANDLE hMapping_ = NULL;
#else
    int fd_ = -1;
#endif

    void map_file() {
#ifdef _WIN32
        hFile_ = CreateFileA(filepath_.c_str(), GENERIC_READ, FILE_SHARE_READ, NULL, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, NULL);
        if (hFile_ == INVALID_HANDLE_VALUE) {
            std::cerr << "Failed to open file: " << filepath_ << "\n";
            std::exit(1);
        }

        LARGE_INTEGER li;
        GetFileSizeEx(hFile_, &li);
        size_ = li.QuadPart;

        if (size_ == 0) return;

        hMapping_ = CreateFileMappingA(hFile_, NULL, PAGE_READONLY, 0, 0, NULL);
        if (hMapping_ == NULL) {
            CloseHandle(hFile_);
            std::cerr << "Failed to create file mapping\n";
            std::exit(1);
        }

        data_ = MapViewOfFile(hMapping_, FILE_MAP_READ, 0, 0, 0);
        if (data_ == NULL) {
            CloseHandle(hMapping_);
            CloseHandle(hFile_);
            std::cerr << "Failed to map view of file\n";
            std::exit(1);
        }
#else
        fd_ = open(filepath_.c_str(), O_RDONLY);
        if (fd_ < 0) {
            std::cerr << "Failed to open file: " << filepath_ << "\n";
            std::exit(1);
        }

        struct stat sb;
        if (fstat(fd_, &sb) < 0) {
            close(fd_);
            std::cerr << "Failed to stat file\n";
            std::exit(1);
        }
        size_ = sb.st_size;

        if (size_ == 0) return;

        data_ = mmap(nullptr, size_, PROT_READ, MAP_PRIVATE, fd_, 0);
        if (data_ == MAP_FAILED) {
            close(fd_);
            std::cerr << "Failed to mmap file\n";
            std::exit(1);
        }
#endif
    }

    void unmap_file() {
        if (data_) {
#ifdef _WIN32
            UnmapViewOfFile(data_);
            if (hMapping_) CloseHandle(hMapping_);
            if (hFile_ != INVALID_HANDLE_VALUE) CloseHandle(hFile_);
#else
            munmap(data_, size_);
            if (fd_ >= 0) close(fd_);
#endif
        }
    }
};
