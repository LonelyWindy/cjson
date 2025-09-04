#pragma once
#include <windows.h>
#include <string>
#include <span>
#include <stdexcept>

namespace file_view
{
    class StreamError : public std::runtime_error
    {
    public:
        StreamError(const std::string& error): std::runtime_error(error) {}
    };

    class StreamView
    {
    public:
        StreamView(const std::string& src, bool file_mode = false)
        {
            is_file_mode_ = file_mode;

            if (file_mode)
            {
                // Windows 文件打开和映射
                file_handle_ = ::CreateFileA(
                    src.data(),
                    GENERIC_READ,
                    FILE_SHARE_READ,
                    nullptr,
                    OPEN_EXISTING,
                    FILE_ATTRIBUTE_NORMAL,
                    nullptr
                );

                if (file_handle_ == INVALID_HANDLE_VALUE) throw StreamError("Failed to open file");

                LARGE_INTEGER size;
                if (!::GetFileSizeEx(file_handle_, &size))
                {
                    ::CloseHandle(file_handle_);
                    throw StreamError("Failed to get file size");
                }

                file_size_ = static_cast<uint64_t>(size.QuadPart);

                mapping_handle_ = ::CreateFileMapping(
                    file_handle_,
                    nullptr,
                    PAGE_READONLY,
                    0,
                    0,
                    nullptr
                );

                if (mapping_handle_ == nullptr)
                {
                    ::CloseHandle(file_handle_);
                    throw StreamError("Failed to create file mapping");
                }

                // 初始映射文件开头部分
                map_region(0, min(get_default_window_size(), file_size_));
            }
            else
            {
                data_ptr_ = reinterpret_cast<const char*>(src.data());
                size_ = src.size();
            }
        }

        // 禁止拷贝
        StreamView(const StreamView&) = delete;
        StreamView& operator=(const StreamView&) = delete;

        // 移动构造函数
        StreamView(StreamView&& other) noexcept
        {
            *this = std::move(other);
        }

        // 移动赋值运算符
        StreamView& operator=(StreamView&& other) noexcept
        {
            if (this != &other)
            {
                // 释放当前资源
                unmap_region();
                if (is_file_mode_) 
                {
                    if (mapping_handle_ != INVALID_HANDLE_VALUE) ::CloseHandle(mapping_handle_);
                    if (file_handle_ != INVALID_HANDLE_VALUE) ::CloseHandle(file_handle_);
                }
                // 移动资源
                data_ptr_ = other.data_ptr_;
                size_ = other.size_;
                is_file_mode_ = other.is_file_mode_;
                file_size_ = other.file_size_;

                file_handle_ = other.file_handle_;
                mapping_handle_ = other.mapping_handle_;
                other.file_handle_ = INVALID_HANDLE_VALUE;
                other.mapping_handle_ = INVALID_HANDLE_VALUE;

                mapped_data_ = other.mapped_data_;
                mapped_offset_ = other.mapped_offset_;
                mapped_size_ = other.mapped_size_;

                // 重置源对象
                other.data_ptr_ = nullptr;
                other.size_ = 0;
                other.is_file_mode_ = false;
                other.file_size_ = 0;
                other.mapped_data_ = nullptr;
                other.mapped_offset_ = 0;
                other.mapped_size_ = 0;
            }
            return *this;
        }

        // 析构函数
        ~StreamView()
        {
            unmap_region();
            if (is_file_mode_)
            {
                if (mapping_handle_ != INVALID_HANDLE_VALUE) CloseHandle(mapping_handle_);
                if (file_handle_ != INVALID_HANDLE_VALUE) CloseHandle(file_handle_);
            }
        }

        // 随机访问运算符
        char operator[](uint64_t index) const
        {
            if (index >= size()) {
                throw StreamError("Index out of range.");
            }

            if (!is_file_mode_) {
                // 内存模式：直接访问
                return data_ptr_[index];
            }
            else {
                // 文件模式：确保数据已映射
                ensure_mapped(index);
                return mapped_data_[index - mapped_offset_];
            }
        }

        // 获取数据大小
        uint64_t size() const
        {
            return is_file_mode_ ? file_size_ : size_;
        }

        // 检查是否为空
        bool empty() const
        {
            return size() == 0;
        }

        std::string substr(uint64_t start, uint64_t size = 0)
        {
            if (is_file_mode_)
            {
                if (start + size >= file_size_) throw StreamError("Out of index.");
                ensure_mapped(start);
                
                size = (size != 0 ? size : mapped_size_);
                return std::string(&mapped_data_[start], size);
            }

            if(start + size >= size_) throw StreamError("Out of index.");
            size = (size != 0 ? size : size_);
            return std::string(&data_ptr_[start], size);
        }

    protected:
        // 在文件模式下映射指定区域
        void map_region(uint64_t offset, uint64_t size) const
        {
            if (!is_file_mode_) return;

            // 确保请求的范围在文件大小内
            size = min(size, file_size_ - offset);
            if (size == 0) {
                mapped_data_ = nullptr;
                mapped_offset_ = offset;
                mapped_size_ = 0;
                return;
            }

            // 取消当前映射（如果有）
            unmap_region();

            // Windows 内存映射
            DWORD offset_high = offset >> 32;
            DWORD offset_low = offset & 0xFFFFFFFF;
            

            mapped_data_ = static_cast<const char*>(MapViewOfFile(
                mapping_handle_,
                FILE_MAP_READ,
                offset_high,
                offset_low,
                size
                ));

            if (!mapped_data_) {
                throw StreamError("Failed to map view of file. Code = " + std::to_string(::GetLastError()));
            }

            mapped_offset_ = offset;
            mapped_size_ = size;
        }

        // 取消当前映射
        void unmap_region() const
        {
            if (mapped_data_)
            {
                ::UnmapViewOfFile(mapped_data_);
                mapped_data_ = nullptr;
                mapped_size_ = 0;
            }
        }

        // 确保指定位置在映射窗口中
        void ensure_mapped(uint64_t position) const
        {
            if (!is_file_mode_) return;

            // 如果位置已经在当前映射窗口中，直接返回
            if (mapped_data_ && position >= mapped_offset_ && position < mapped_offset_ + mapped_size_) {
                return;
            }

            // 计算新的映射窗口
            uint64_t window_size = get_default_window_size();
            uint64_t window_start = (position / window_size) * window_size;
            window_size = min(window_size, file_size_ - window_start);

            map_region(window_start, window_size);
        }

        uint64_t get_default_window_size() const
        {
            static uint64_t default_size = 1024 * 64; // 64k

            static bool is_initilazed = false;
            if (!is_initilazed)
            {
                is_initilazed = true;

                SYSTEM_INFO sys_info;
                ::GetSystemInfo(&sys_info);
                default_size = sys_info.dwAllocationGranularity;

                // 通常分配粒度是64KB，但我们希望有更大的窗口以提高效率
                default_size *= 4; // 通常为256KB

                // 确保窗口大小在合理范围内
                const uint64_t min_size = 4 * 1024;    // 最小4KB
                const uint64_t max_size = 4 * 1024 * 1024; // 最大4MB

                if (default_size < min_size) default_size = min_size;
                else if (default_size > max_size) default_size = max_size;
            }
            return default_size;
        }

    private:
        // 内存模式下的数据指针
        const char* data_ptr_ = nullptr;
        uint64_t size_ = 0;

        // 当前映射的窗口
        mutable const char* mapped_data_ = nullptr;
        mutable uint64_t mapped_offset_ = 0;
        mutable uint64_t mapped_size_ = 0;

        // 映射窗口大小（可调整），默认4k
        static const uint64_t DEFAULT_WINDOW_SIZE = 0x1000;

        bool is_file_mode_ = false;

        HANDLE file_handle_ = INVALID_HANDLE_VALUE;
        HANDLE mapping_handle_ = INVALID_HANDLE_VALUE;

        uint64_t file_size_ = 0;
    };
}
