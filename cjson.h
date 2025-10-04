#pragma once

#include <unordered_map>
#include <string>
#include <vector>
#include <sstream>
#include <fstream>
#include <stdexcept>
#include <iomanip>
#include <variant>
#include <any>
#include <cstdarg>
#include <functional>
#include "file_view.h"

namespace cjson
{
    class Str;
    class List;
    class Dict;

    namespace exceptions
    {
        class CommonException : public std::runtime_error
        {
        public:
            CommonException(const std::string& err)
                :std::runtime_error(err)
            {

            }
        };

        class JValue : public std::runtime_error
        {
        public:
            JValue(const std::string& err): std::runtime_error(err) {}
        };

        class Dict : public std::runtime_error
        {
        public:
            Dict(const std::string& err)
                : std::runtime_error(err)
            {

            }
        };

        class List : public std::runtime_error
        {
        public:
            List(const std::string& err)
                : std::runtime_error(err)
            {

            }
        };

        class Str : public std::runtime_error
        {
        public:
            Str(const std::string& err)
                : std::runtime_error(err)
            {

            }
        };

    };
    // json元素封装：任意类型，并提供对应的类型转换接口
    class JValue
    {
    public:
        std::any any_value_;
    public:
        JValue() = default;
        JValue(const JValue& obj) { any_value_ = obj.any_value_; }
        JValue(JValue&& obj) noexcept { any_value_ = std::move(obj.any_value_); }

        JValue(const int32_t value): any_value_(value) {}
        JValue(const uint32_t value): any_value_(value) {}
        JValue(const int64_t value): any_value_(value) {}
        JValue(const uint64_t value): any_value_(value) {}
        JValue(const double value): any_value_(value) {}
        JValue(const char* value): any_value_(value) {}
        JValue(const bool value): any_value_(value) {}
        JValue(const nullptr_t value): any_value_(value) {}
        JValue(const std::any& value): any_value_(value) {}
        JValue(std::any&& value): any_value_(std::move(value)) {}


        JValue& operator=(const JValue& obj)
        {
            if (this != &obj) { any_value_ = obj.any_value_; }
            return *this;
        }

        JValue& operator=(const std::any& value)
        {
            any_value_ = value;
            return *this;
        }

        JValue& operator=(JValue&& obj) noexcept
        {
            if (this != &obj) { any_value_ = std::move(obj.any_value_); }
            return *this;
        }

        // 内定类型的解释
        int64_t as_int()
        {
            try
            {
                if (any_value_.type() == typeid(JValue))
                    return std::any_cast<int64_t>(std::any_cast<JValue>(any_value_));
                return std::any_cast<int64_t>(any_value_);
            }
            catch (const std::bad_any_cast& e)
            {
                throw exceptions::JValue("Bad type for int.");
            }
        }
        uint64_t as_uint()
        {
            try
            {
                if (any_value_.type() == typeid(JValue))
                    return std::any_cast<uint64_t>(std::any_cast<JValue>(any_value_));
                return std::any_cast<uint64_t>(any_value_);
            }
            catch (const std::bad_any_cast& e)
            {
                throw exceptions::JValue("Bad type for uint.");
            }
        }

        double as_double()
        {
            try
            {
                if (any_value_.type() == typeid(JValue))
                    return std::any_cast<double>(std::any_cast<JValue>(any_value_));
                return std::any_cast<double>(any_value_);
            }
            catch (const std::bad_any_cast& e)
            {
                throw exceptions::JValue("Bad type for double.");
            }
        }

        nullptr_t as_null()
        {
            try
            {
                if (any_value_.type() == typeid(JValue))
                    return std::any_cast<nullptr_t>(std::any_cast<JValue>(any_value_));
                return std::any_cast<nullptr_t>(any_value_);
            }
            catch (const std::bad_any_cast& e)
            {
                throw exceptions::JValue("Bad type for nullptr_t.");
            }
        }

        List& as_list()
        {
            try
            {
                if (any_value_.type() == typeid(JValue))
                    return std::any_cast<JValue&>(any_value_).as_list();
                return std::any_cast<List&>(any_value_);
            }
            catch (const std::bad_any_cast& e)
            {
                throw exceptions::JValue("Bad type for List.");
            }
        }

        Dict& as_dict()
        {
            try
            {
                if (any_value_.type() == typeid(JValue))
                    return std::any_cast<JValue&>(any_value_).as_dict();
                return std::any_cast<Dict&>(any_value_);
            }
            catch (const std::bad_any_cast& e)
            {
                throw exceptions::JValue("Bad type for Dict.");
            }
        }

        Str& as_str()
        {
            try
            {
                if (any_value_.type() == typeid(JValue&))
                    return std::any_cast<JValue&>(any_value_).as_str();
                return std::any_cast<Str&>(any_value_);
            }
            catch (const std::bad_any_cast& e)
            {
                throw exceptions::JValue("Bad type for Str.");
            }
        }

        const List& as_list() const
        {
            try
            {
                if (any_value_.type() == typeid(const JValue&))
                    return std::any_cast<const JValue&>(any_value_).as_list();
                return std::any_cast<const List&>(any_value_);
            }
            catch (const std::bad_any_cast& e)
            {
                throw exceptions::JValue("Bad type for List.");
            }
        }

        const Dict& as_dict() const
        {
            try
            {
                if (any_value_.type() == typeid(const JValue&))
                    return std::any_cast<const JValue&>(any_value_).as_dict();
                return std::any_cast<const Dict&>(any_value_);
            }
            catch (const std::bad_any_cast& e)
            {
                throw exceptions::JValue("Bad type for Dict.");
            }
        }

        const Str& as_str() const
        {
            try
            {
                if (any_value_.type() == typeid(const JValue&))
                    return std::any_cast<const JValue&>(any_value_).as_str();
                return std::any_cast<const Str&>(any_value_);
            }
            catch (const std::bad_any_cast& e)
            {
                throw exceptions::JValue("Bad type for Str.");
            }
        }

        // 用于用户自定类型的解释
        template<typename _Ty>
        _Ty& as_other()
        {
            try
            {
                if (any_value_.type() == typeid(JValue&))
                    return std::any_cast<JValue&>(any_value_).as_other<_Ty>();
                return std::any_cast<_Ty&>(any_value_);
            }
            catch (const std::bad_any_cast& e)
            {
                throw exceptions::JValue(std::string("Bad type for ") + typeid(_Ty).raw_name());
            }
        }

        // 用于用户自定类型的解释
        template<typename _Ty>
        const _Ty& as_other() const
        {
            try
            {
                if (any_value_.type() == typeid(const JValue&))
                    return std::any_cast<const JValue&>(any_value_).as_other<_Ty>();
                return std::any_cast<const _Ty&>(any_value_);
            }
            catch (const std::bad_any_cast& e)
            {
                throw exceptions::JValue(std::string("Bad type for ") + typeid(_Ty).raw_name());
            }
        }
    };

    using JInterpreter = std::function <JValue(file_view::StreamView& json, size_t current_pos, size_t& end_pos)>;
    
    using ObjDumper = std::function<std::string(const std::any& obj, int indent, int current_indent, bool first)>;
    // 用户通过调用该方法注册自己的json解释器和对象序列化json方法
    template<typename _Ty>
    void register_json_interpreter(ObjDumper dumper, JInterpreter interpreter);

    namespace core
    {
        struct JsonMagician
        {
            ObjDumper dumper;
            JInterpreter interpreter;
        };
      
        // 存储用户自定义json解释器
        static std::unordered_map<std::string, JsonMagician> json_magicians;
        // 序列化任意类型为json字符串
        __inline std::string dump_value(const std::any& object, int indent = 0, int current_indent = 0, bool first = true);
    };

    /**
    * @brief 反序列化json为对象
    * @param[in] 
    *   json：json字符串
    *   
    *   end_pos: 可空，保存解析完毕json的位置
    * @return 
    *   JValue对象，可通过该对象的类型解释方法还原对应类型的对象
    * @note 
    *   该方法解析失败时会抛出CommonException类型的异常
    */
    __inline JValue loads(file_view::StreamView&& json, size_t* end_pos = nullptr);

    // 序列化为json字符串
    __inline std::string dumps(const std::any& object, int indent = 0)
    {
        return core::dump_value(object, indent);
    }

    namespace util
    {
        // 转义字符串中的特殊字符
        __inline std::string escape_string(const std::string& s);

        // 比较两个std::any对象是否相等
        __inline bool any_equal(const std::any& one, const std::any& two);
    };

    template<typename _Ty>
    void register_json_interpreter(ObjDumper dumper, JInterpreter interpreter) { core::json_magicians.insert({ typeid(_Ty).raw_name(), {dumper,interpreter} }); }


    // 自定义Str类型，对应std::string
    class Str
    {
    private:
        std::string value_;
    public:
        Str() = default;
        Str(const std::string& value): value_(value) {}
        Str(const char* value): value_(value) {}
        Str(char* value): value_(value) {}
        Str(double value): value_(std::to_string(value)) {}     // 只保留6位小数
        Str(int64_t value): value_(std::to_string(value)) {}
        Str(uint64_t value): value_(std::to_string(value)) {}
        Str(int32_t value): value_(std::to_string(value)) {}
        Str(uint32_t value): value_(std::to_string(value)) {}


        const std::string& str() const { return value_; }

        void format(const char* fmt, ...)
        {
            va_list args;
            va_start(args, fmt);
            format_internal(fmt, args);
            va_end(args);
        }

        Str substr(size_t start, size_t len)
        {
            return Str(value_.substr(start, len));
        }

        void append(const char* s) { value_.append(s); }

        size_t rfind(const char chr, size_t offset = 0) { return value_.rfind(chr, offset); }
        size_t find(const char chr, size_t offset = 0) { return value_.find(chr, offset); }

        const size_t size() const { return value_.size(); }
        
        // 重载比较运算符，用于map键
        const bool operator<(const Str& other) const { return value_ < other.value_; }
        const bool operator==(const Str& other) const { return value_ == other.value_; }

        void operator+=(const char chr) { value_ += chr; }
        void operator+=(const char* str) { value_ += str; }
        void operator+=(const Str& str) { value_ += str.value_; }

        const char operator[](size_t id) const { return value_[id]; }
        char& operator[](size_t id) 
        {
            if (id > value_.size()) throw exceptions::Str("Out of range.");
            return value_[id]; 
        }
        // 重载通过<<运算符追加
        Str& operator<<(const char* s)
        {
            value_ += s; 
            return *this;
        }
        Str& operator<<(int32_t v)
        {
            value_ += std::to_string(v);
            return *this;
        }
        Str& operator<<(long v)
        {
            value_ += std::to_string(v);
            return *this;
        }
        Str& operator<<(uint32_t v)
        {
            value_ += std::to_string(v); 
            return *this;
        }
        Str& operator<<(int64_t v)
        {
            value_ += std::to_string(v); 
            return *this;
        }
        Str& operator<<(uint64_t v)
        {
            value_ += std::to_string(v);
            return *this;
        }
        Str& operator<<(double v)
        {
            value_ += std::to_string(v); 
            return *this;
        }
        Str& operator+(const Str& s)
        {
            value_ += s.value_;
            return *this;
        }
        // 重载流输出
        friend std::ostream& operator<<(std::ostream& os, const Str& s) { return os << s.value_; }
        // 重载流输入
        friend std::istream& operator>>(std::istream& is, Str& s) 
        {
            size_t size = 0;
            char ch = 0;
            s.value_.resize(256);
            while (is.get(ch) && !std::isspace(ch))
            {
                if (size + 1 >= s.value_.capacity())
                {
                    s.value_.resize(s.value_.capacity() * 2);
                }
                s.value_[size++] = ch;
            }
        }

        struct Hash
        {
            size_t operator()(const Str& str) const
            {
                return std::hash<std::string>()(str.str());
            }
        };
    protected:
        void format_internal(const char* fmt, va_list args)
        {
            // 先获取所需长度
            va_list args_copy;
            va_copy(args_copy, args);
            int length = vsnprintf(nullptr, 0, fmt, args_copy);
            va_end(args_copy);

            auto buf_size = length + 1;
            
            value_.resize(buf_size);
            // 进行格式化
            vsnprintf(value_.data(), buf_size, fmt, args);
        }
    };
    

    // 自定义List类型，std::vector的加强版，支持存储混合类型元素
    class List
    {
    private:
        std::vector<JValue> value_;
    public:
        template<typename... Args>
        List(const JValue& param, Args&&... args)
        {
            value_.emplace_back(param);
            (value_.emplace_back(std::forward<Args>(args)), ...);
        }

        List() = default;
        List(const List& other): value_(other.value_) {}
        List(List&& other) noexcept : value_(std::move(other.value_)) {}

        // 添加元素
        template<typename _Ty>
        void append(const _Ty& element) { value_.push_back(JValue(element)); }

        // 获取大小
        size_t size() const { return value_.size(); }

        // 获取指定元素的下标
        size_t index(const std::any& v)
        {
            for (size_t i = 0; i < value_.size(); i++)
            {
                if (util::any_equal(value_[i].any_value_, v)) return i;
            }

            return -1;
        }

        // 访问元素并修改
        JValue& operator[](size_t index) { return value_.at(index); }

        // 只访问元素
        const JValue& operator[](size_t index) const
        {
            if (index >= value_.size()) throw exceptions::List("List object: Out of range.");

            return value_[index];
        }

        // 重载比较函数
        const bool operator==(const List& other) const
        {
            // 数量不同必然不相等
            if (value_.size() != other.size()) return false;

            for (size_t i = 0; i < value_.size(); i++)
            {
                if (!util::any_equal(value_[i], other.value_[i])) return false;
            }

            return true;
        }

        // 重载拷贝赋值
        List& operator=(const List& list)
        {
            if (this != &list)
            {
                value_.clear();
                for (const auto& v : list.value_) value_.push_back(v);
            }
            return *this;
        }

        // 重载移动赋值拷贝
        List& operator=(List&& list) noexcept
        {
            if(this != &list) value_ = std::move(list.value_);
        }

        friend std::ostream& operator<<(std::ostream& os, const List& list)
        {
            os << dumps(list);
            return os;
        }

        friend std::istream& operator>>(std::istream& is, List& list)
        {
            std::string json;
            is >> json;
            list = cjson::loads(json).as_list();
            return is;
        }

        // 删除元素
        template<typename _Ty>
        void erase(_Ty&& v) { value_.erase(std::forward<_Ty>(v)); /* 通过完美转发，原封不动地将删除元素的工作转发到对应的原生接口上。 */ }

        // 迭代器支持
        auto begin() { return value_.begin(); }
        auto end() { return value_.end(); }
        auto begin() const { return value_.begin(); }
        auto end() const { return value_.end(); }

    };

    // std::map的加强版，支持存储混合类型元素
    class Dict
    {
    private:
        std::unordered_map<Str, JValue, Str::Hash> value_;

    public:
        Dict() = default;
        Dict(const Dict& object): value_(object.value_) {}
        Dict(Dict&& object) noexcept: value_(std::move(object.value_)) {}

        // 添加元素
        template<typename T>
        void insert(T&& key, const std::any& value) { value_[std::forward<T>(key)] = value; }

        // 判断指定元素是否存在
        bool contain(const Str& key) { return value_.find(key) != value_.end(); }
        
        // 获取元素个数
        size_t size() const { return value_.size(); }

        // 访问并修改元素
        JValue& operator[](const Str& key) { return value_[key]; }
        
        // 只访问元素
        const JValue& operator[](const Str& key) const
        {
           const auto& fd = value_.find(key);
           if (fd == value_.end()) throw exceptions::Dict("Dict object: Key not found.");
           return fd->second;
        }

        // 重载比较函数
        const bool operator==(const Dict& other) const
        {
            // 数量不同必然不相等
            if (value_.size() != other.value_.size()) return false;

            for (const auto& [k, v] : value_)
            {
                const auto fd = other.value_.find(k);
                if (fd == other.value_.end()) return false;
                if (!util::any_equal(v.any_value_, fd->second.any_value_)) return false;
            }

            return true;
        }

        Dict& operator=(const Dict& object)
        {
            if (this != &object)
            {
                value_ = object.value_;
            }

            return *this;
        }

        Dict& operator=(Dict&& object) noexcept
        {
            if (this != &object)
            {
                value_ = std::move(object.value_);
            }

            return *this;
        }

        friend std::ostream& operator<<(std::ostream& os, const Dict& dict)
        {
            os << dumps(dict);
            return os;
        }

        friend std::istream& operator>>(std::istream& is, Dict& dict)
        {
            std::string json;
            is >> json;
            dict = cjson::loads(json).as_dict();
            return is;
        }

        // 删除元素
        template<typename _Ty>
        void erase(_Ty&& v) { value_.erase(std::forward<_Ty>(v)); }
        
        auto find(const Str& key) { return value_.find(key); }
        // 迭代器支持
        auto begin() { return value_.begin(); }
        auto end() { return value_.end(); }
        auto begin() const { return value_.begin(); }
        auto end() const { return value_.end(); }
    };

    namespace util
    {
        // 辅助函数：转移字符串中的特殊字符
        __inline std::string escape_string(const std::string& s)
        {
            std::ostringstream oss;
            for (char c : s) {
                switch (c) {
                case '"': oss << "\\\""; break;
                case '\\': oss << "\\\\"; break;
                case '\b': oss << "\\b"; break;
                case '\f': oss << "\\f"; break;
                case '\n': oss << "\\n"; break;
                case '\r': oss << "\\r"; break;
                case '\t': oss << "\\t"; break;
                default:
                    if (c < 0x20 || (c >= 0x7F && c <= 0xFF))
                        oss << "\\u" << std::hex << std::setw(4) << std::setfill('0') << static_cast<int>(static_cast<unsigned char>(c));
                    else
                        oss << c;
                }
            }
            return oss.str();
        }

        // 比较两个std::any对象是否相等
        __inline bool any_equal(const std::any& one, const std::any& two)
        {
            // 类型不同不能比较
            if (one.type() != two.type()) return false;

            // 一个有值一个没值必然不相等
            bool equal = one.has_value() && two.has_value();
            if (!equal) return equal;

            try
            {
                if (one.type() == typeid(nullptr)) return std::any_cast<nullptr_t>(one) == std::any_cast<nullptr_t>(two);
                else if (one.type() == typeid(bool)) return std::any_cast<bool>(one) == std::any_cast<bool>(two);
                else if (one.type() == typeid(double)) return std::any_cast<double>(one) == std::any_cast<double>(two);
                else if (one.type() == typeid(int64_t)) return std::any_cast<int64_t>(one) == std::any_cast<int64_t>(two);
                else if (one.type() == typeid(uint64_t)) return std::any_cast<uint64_t>(one) == std::any_cast<uint64_t>(two);
                else if (one.type() == typeid(uint8_t)) return std::any_cast<uint8_t>(one) == std::any_cast<uint8_t>(two);
                else if (one.type() == typeid(int8_t)) return std::any_cast<int8_t>(one) == std::any_cast<int8_t>(two);
                else if (one.type() == typeid(char)) return std::any_cast<char>(one) == std::any_cast<char>(two);
                else if (one.type() == typeid(Str)) return std::any_cast<Str>(one) == std::any_cast<Str>(two);
                else if (one.type() == typeid(List)) return std::any_cast<List>(one) == std::any_cast<List>(two);
                else if (one.type() == typeid(Dict)) return std::any_cast<Dict>(one) == std::any_cast<Dict>(two);
            }
            catch (const std::bad_any_cast& e)
            {
                return false;
            }

            return false;
        }

    };
    
    namespace core
    {
        // 序列化任意类型为json字符串
        __inline std::string dump_value(const std::any& object, int indent /*= 0*/, int current_indent /*= 0*/, bool first /*= true*/)
        {
            std::ostringstream oss;

            if (object.type() == typeid(nullptr))
            {
                oss << "null";
            }
            else if (object.type() == typeid(bool))
            {
                oss << (std::any_cast<bool>(object) ? "true" : "false");
            }
            else if (object.type() == typeid(char))
            {
                oss << static_cast<int>(std::any_cast<char>(object));
            }
            else if (object.type() == typeid(int8_t))
            {
                oss << std::any_cast<int8_t>(object);
            }
            else if (object.type() == typeid(int16_t))
            {
                oss << std::any_cast<int16_t>(object);
            }
            else if (object.type() == typeid(int32_t))
            {
                oss << std::any_cast<int32_t>(object);
            }
            else if (object.type() == typeid(int64_t))
            {
                oss << std::any_cast<int64_t>(object);
            }
            else if (object.type() == typeid(uint8_t))
            {
                oss << std::any_cast<uint8_t>(object);
            }
            else if (object.type() == typeid(uint16_t))
            {
                oss << std::any_cast<uint16_t>(object);
            }
            else if (object.type() == typeid(uint32_t))
            {
                oss << std::any_cast<uint32_t>(object);
            }
            else if (object.type() == typeid(uint64_t))
            {
                oss << std::any_cast<uint64_t>(object);
            }
            else if (object.type() == typeid(double))
            {
                oss << std::to_string(std::any_cast<double>(object));
            }
            else if (object.type() == typeid(const char*))
            {
                oss << '"' << util::escape_string(std::any_cast<const char*>(object)) << '"';
            }
            else if (object.type() == typeid(char*))
            {
                oss << '"' << util::escape_string(std::any_cast<char*>(object)) << '"';
            }
            else if (object.type() == typeid(Str))
            {
                auto str = std::any_cast<Str>(object);
                oss << '"' << util::escape_string(str.str()) << '"';
            }
            else if (object.type() == typeid(List))
            {
                auto list = std::any_cast<List>(object);
                oss << '[';

                if (list.size() == 0)
                {
                    oss << ']';
                }
                else
                {
                    if (indent) oss << '\n';

                    for (size_t i = 0; i < list.size(); i++)
                    {
                        if (indent) oss << std::string(indent + current_indent, ' ');
                        oss << core::dump_value(list[i].any_value_, indent, indent + current_indent, false);
                        if (i >= list.size() - 1)
                        {
                            if (indent) oss << '\n';
                            if (!first && indent) oss << std::string(current_indent, ' ');
                            oss << ']';
                        }
                        else
                        {
                            oss << ',';
                            if (indent) oss << '\n';
                        }
                    }
                }
            }
            else if (object.type() == typeid(Dict))
            {
                auto dict = std::any_cast<Dict>(object);
                oss << '{';

                if (dict.size() == 0)
                {
                    oss << '}';
                }
                else
                {
                    if (indent) oss << '\n';

                    size_t n = 0;
                    for (const auto& [k, v] : dict)
                    {
                        if (indent) oss << std::string(indent + current_indent, ' ');
                        oss << core::dump_value(k) << (indent ? ": " : ":");
                        oss << core::dump_value(v.any_value_, indent, current_indent + indent, false);

                        if (++n >= dict.size())
                        {
                            if (indent) oss << '\n';
                            if (!first && indent) oss << std::string(current_indent, ' ');
                            oss << '}';
                        }
                        else
                        {
                            oss << ',';
                            if (indent) oss << '\n';
                        }
                    }
                }
            }
            else if (object.type() == typeid(JValue))
            {
                oss << dump_value(std::any_cast<JValue>(object).any_value_, indent, current_indent, first);
            }
            else
            {
                // 尝试调用用户指定的解析器
                auto method = core::json_magicians.find(object.type().raw_name());
                if(method == json_magicians.end())
                    throw exceptions::CommonException("dumps(): The type is not supported.");

                if(method->second.dumper)
                    oss << method->second.dumper(object, indent, current_indent, first);
            }

            return oss.str();
        }
    };

    
    __inline cjson::JValue loads(file_view::StreamView&& json, size_t* end_pos /*= nullptr*/)
    {
        class JsonParser
        {
        public:
            mutable file_view::StreamView json_;
            size_t pos_ = 0;
            
        public:
            JsonParser(file_view::StreamView&& json_view): json_(std::move(json_view)) {}

            JValue parse_json()
            {
                if (pos_ >= json_.size()) throw exceptions::CommonException("JsonParser(): Invalid json.");

                switch (json_[pos_])
                {
                case 'n': return parse_literal("null", nullptr);
                case 't': return parse_literal("true", true);
                case 'f': return parse_literal("false", false);
                case '{': return JValue(std::move(parse_dict()));
                case '[': return JValue(std::move(parse_list()));
                case '"': return JValue(std::move(parse_str()));
                case '-':
                case '0':
                case '1':
                case '2':
                case '3':
                case '4':
                case '5':
                case '6':
                case '7':
                case '8':
                case '9':
                    return parse_number();
                default:
                {
                    JValue result = nullptr;
                    size_t end_pos = 0;
                    // 尝试调用用户自定义的解释器去解析 
                    for (auto& [_, interpreter] : core::json_magicians)
                    {
                        try
                        {
                            if(interpreter.interpreter)
                                result = std::move(interpreter.interpreter(json_, pos_, end_pos));
                        }
                        catch (const std::exception& e)
                        {
                            end_pos = 0;
                            result = nullptr;
                        }
                    }

                    if (result.any_value_.type() == typeid(nullptr_t))
                    {
                        auto msg = Str();
                        msg << "Unexpected character '" << json_[pos_] << "' at position " << pos_;
                        throw exceptions::CommonException(msg.str());
                    }

                    pos_ = end_pos;
                    return result;
                }
                }
            }

        protected:
            void next(const size_t offset = 1)
            {
                // 如果存在特殊字符则跳过
                while (json_[pos_] == '\t' || json_[pos_] == '\r' || json_[pos_] == '\n' || json_[pos_] == ' ')
                {
                    if(pos_ + 1 > json_.size  ()) throw exceptions::CommonException("JsonParser(): Out of range.");
                    pos_++;
                }

                // 最后再向后移动一位
                if (pos_ + offset > json_.size()) throw exceptions::CommonException("JsonParser(): Out of range.");
                pos_ += offset;

                if (pos_ < json_.size())
                {
                    // 再过一遍特殊字符
                    while (json_[pos_] == '\t' || json_[pos_] == '\r' || json_[pos_] == '\n' || json_[pos_] == ' ')
                    {
                        if (pos_ + 1 >= json_.size()) break;
                        pos_++;
                    }
                }
            }

            Str parse_str()
            {
                //expect('"');
                //// 跳过当前字符串标识符
                next();
                Str tmp;
                while (json_[pos_] != '"')
                {
                    // 解析转义字符
                    if (json_[pos_] == '\\')
                    {
                        next();
                        switch (json_[pos_])
                        {
                        case '\\': tmp += '\\'; break;
                        case 't': tmp += '\t'; break;
                        case 'r': tmp += '\r'; break;
                        case 'b': tmp += '\b'; break;
                        case 'f': tmp += '\f'; break;
                        case '"': tmp += '"'; break;
                        case 'n': tmp += '\n'; break;
                        case 'u': 
                        {
                            next();
                            // 取4个字符作为int类型，直接赋值给Str
                            auto s = std::string(json_.substr(pos_, 4));
                            auto c = std::stoi(s,nullptr,16);
                            tmp += c;
                            next(3);
                        }break;
                        default:
                            throw exceptions::CommonException("Invalid json.");
                        }
                        next();
                        continue;
                    }

                    tmp += json_[pos_];
                    next();
                }
                return tmp;
            }

            Dict parse_dict()
            {
                //expect('{');
                next();
                Dict result;

                while (json_[pos_] != '}')
                {
                    if (json_[pos_] == ',') next();
                    auto key = parse_str();
                    next();
                    expect(':');
                    next();
                    auto val = parse_json();
                    result.insert(key, val);
                    if (json_[pos_] == '}') break;
                    next();
                }
                next();
                return result;
            }

            List parse_list()
            {
                /*expect('[');*/
                // Skip current character
                next();

                List result;
                while (json_[pos_] != ']')
                {
                    if (json_[pos_] == ',') next();
                    result.append(parse_json());
                    if (json_[pos_] == ']') break;
                    next();
                }
                next();
                return result;
            }

            std::any parse_number()
            {
                // 临时存储数字部分的字符串
                std::string tmp;
                bool is_sign = false;
                bool is_double = false;
                // 字符串开头如果是'-'，则表示一个有符号数
                if (json_[pos_] == '-')
                {
                    is_sign = true;
                    next();
                }
                // 如果字符串中存在'.'，则表示这是一个double类型的数据，按照double类型反序列化
                while (std::isdigit  (json_[pos_]) || json_[pos_] == '.')
                {
                    if (json_[pos_] == '.') is_double = true;
                    tmp += json_[pos_];
                    next();
                }

                if (is_double) return is_sign ? -std::stod(tmp) : std::stod(tmp);
                if (is_sign) return -std::stoll(tmp);
                return std::stoull(tmp);
            }

            std::any parse_literal(const std::string_view& literal, const std::any& value)
            {
                for (const auto& c : literal)
                {
                    expect(c);
                    next();
                }

                return value;
            }

            void expect(char chr)
            {
                Str msg;
                msg << "Expect '" << chr << "', but '" << json_[pos_] << "' at pos:" << pos_;
                if (json_[pos_] != chr) throw exceptions::CommonException(msg.str());
            }
        };

        auto parser = JsonParser(std::move(json));

        auto result = parser.parse_json();

        if(end_pos) *end_pos = parser.pos_;

        return result;
    }
};
