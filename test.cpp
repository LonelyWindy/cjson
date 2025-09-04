#include "cjson.h"
#include <iostream>
#include <vector>

class Custom
{
private:
    int32_t age_ = 0;
    bool female_ = false;
    std::string name_;
    cjson::List likes_;
public:
    Custom() = default;
    Custom(int32_t age, bool female, const std::string& name, const cjson::List& likes)
        : age_(age)
        , female_(female)
        , name_(name)
        , likes_(likes)
    { }

    int32_t get_age() const { return age_; }
    bool get_gender() const { return female_; }
    const std::string& get_name() const { return name_; }
    const cjson::List& get_likes() const { return likes_; }

    void set_age(const int32_t age) { age_ = age; }
    void set_gender(const bool female) { female_ = female; }
    void set_name(const std::string& name) { name_ = name; }
    void set_likes(const cjson::List& likes) { likes_ = likes; }
};

std::string dump_custom(const std::any& object, int indent, int current_indent, bool first)
{
    auto custom = std::any_cast<Custom>(object);

    std::ostringstream oss;
    if (indent)
    {
        oss << "<\n";
        oss << std::string(indent, ' ') << "age: " << custom.get_age() << ",\n";
        oss << std::string(indent, ' ') << "gender: " << (custom.get_gender() ? "female" : "male") << ",\n";
        oss << std::string(indent, ' ') << "name: " << custom.get_name() << ",\n";
        oss << std::string(indent, ' ') << "likes: " << cjson::core::dump_value(custom.get_likes(), indent, indent + current_indent, false) << "\n";
        oss << ">";
    }
    else
    {
        oss << '<';

        oss << "age: " << custom.get_age() 
            << ", gender: " << (custom.get_gender() ? "female" : "male") 
            << ", name: " << custom.get_name() 
            << ", likes: " << custom.get_likes();

        oss << '>';
    }

    return oss.str();
}

cjson::JValue load_custom(file_view::StreamView& json, size_t current_pos, size_t& end_pos) 
{
    /*
     * <
            age: 32,
            gender: male,
            name: Cxk,
            likes: [
                "Sing",
                "Dump",
                "Rap"
            ]
        >
     **/
    Custom result;

    auto skip = [&](size_t offset = 1)
        {
            while (json[current_pos] == '\t' || json[current_pos] == '\r' || json[current_pos] == '\n' || json[current_pos] == ' ')
            {
                if (current_pos + 1 > json.size()) throw std::runtime_error("JsonParser(): Out of range.");
                current_pos++;
            }

            if (current_pos + offset > json.size()) throw std::runtime_error("JsonParser(): Out of range.");
            current_pos += offset;

            if (current_pos < json.size())
            {
                while (json[current_pos] == '\t' || json[current_pos] == '\r' || json[current_pos] == '\n' || json[current_pos] == ' ')
                {
                    if (current_pos + 1 > json.size()) throw std::runtime_error("JsonParser(): Out of range.");
                    current_pos++;
                }
            }
        };

    auto parse_field_value = [&]()
        {
            std::string temp;
            while (json[current_pos] != ',')
            {
                temp += json[current_pos++];
                if (current_pos >= json.size())
                    return std::string("");
            }
            skip();
            return temp;
        };

    auto expect_sequence = [&](const std::string& expect)
        {
            size_t i = 0;
            while (json[current_pos] == expect[i]) skip(), i++;
            if (current_pos >= json.size()) throw std::runtime_error("Custom::parser(): Invalid json.");
            if (i < expect.size()) return false;
            return true;
        };

    if(json[current_pos] != '<') return nullptr;

    skip();
    
    if (current_pos >= json.size()) return nullptr;

    if (!expect_sequence("age:")) return nullptr;
    result.set_age(std::stoi(parse_field_value()));
    
    if (!expect_sequence("gender:")) return nullptr;
    result.set_gender(parse_field_value() == "female" ? true : false);

    if (!expect_sequence("name:")) return nullptr;
    result.set_name(parse_field_value());

    size_t end = 0;

    if (!expect_sequence("likes:")) return nullptr;
    result.set_likes(cjson::loads(json.substr(current_pos), &end).as_list());

    end_pos = current_pos + end;
    return cjson::JValue(result);
}

void test_list()
{
    auto l = cjson::List("fesd", 156, -8879, true, -748.4854, 'F');
    auto json = cjson::dumps(l,4);
    std::cout << json << std::endl;
    auto new_l = cjson::loads(json);
    std::cout << new_l.as_list() << std::endl;
}


void test_dict()
{
    auto d = cjson::Dict();
    d["fe"] = "defr5y5";
    d["45t45"] = 156;
    d[454] = -156056;
    d[-54] = 545.07;
    auto json = cjson::dumps(d,4);
    std::cout << json << std::endl;
    auto new_d = cjson::loads(json);
    std::cout << new_d.as_dict() << std::endl;
}

void test_nested_list()
{
    auto l1 = cjson::List("fesd", 156, -8879, false, -748.4854, 'F');
    auto l2 = cjson::List("{fesd}", "s\ta44\r5\a5y\n", -56.454, 0x45489, nullptr, 'F4t\t');
    auto l3 = cjson::List();
    l3.append(l1);
    l3.append("dt4t");
    l3.append(l2);
    l3.append(cjson::List());
    auto json = cjson::dumps(l3,4);
    std::cout << json << std::endl;
    auto new_d = cjson::loads(json);
    std::cout << new_d.as_list() << std::endl;
}

void test_nested_dict()
{
    auto d = cjson::Dict();
    d["fe"] = "defr5y5";
    d["45t45"] = 156;
    d[454] = -156056;
    d[-54] = cjson::Dict();
    d[55] = cjson::Dict();
    d[55].as_dict()[56] = "efgerg";
    d[55].as_dict()[-56] = 0.41564;
    d[55].as_dict()[0.415] = -464;

    auto d2 = cjson::Dict();
    d2["5tg\r"] = "{g5y\t6}";
    d2[0.458] = 548.154;

    d["\n"] = d2;

    auto json = cjson::dumps(d,4);
    std::cout << json << std::endl;
    auto new_d = cjson::loads(json);
    std::cout << new_d.as_dict() << std::endl;
}

void test_confusion_list_and_dict1()
{
    auto d = cjson::Dict();
    auto l2 = cjson::List("{fesd}", "s\ta44\r5\a5y\n", -56.454, 0x45489, nullptr, 'F4t\t', false, true);
    d.insert(45, l2);
    auto l1 = cjson::List("fesd", 156, -8879, false, -748.4854, 'F');
    l1.append(d);
    auto json = cjson::dumps(l1, 4);
    std::cout << json << std::endl;
    auto new_d = cjson::loads(json);
    std::cout << new_d.as_list() << std::endl;
}

void test_confusion_list_and_dict2()
{
    auto d = cjson::Dict();
    auto l2 = cjson::List("{fesd}", "s\ta44\r5\a5y\n", -56.454, 0x45489, nullptr, 'F4t\t', false, true);
    d.insert(45, l2);
    auto l1 = cjson::List("fesd", 156, -8879, false, -748.4854, 'F');
    l1.append(d);
    d[87.15] = l1;
    auto json = cjson::dumps(d, 4);
    std::cout << json << std::endl;
    auto new_d = cjson::loads(json);
    std::cout << new_d.as_dict() << std::endl;
}

void test_custom()
{
    Custom c(32, false, "Cxk", { "Sing","Dump","Rap" });
    auto json = cjson::dumps(c, 4);
    std::cout << json << std::endl;
    
    auto obj = cjson::loads(json);
    if (obj.any_value_.type() == typeid(Custom))
    {
        std::cout << "Suc\n";
        std::cout << cjson::dumps(obj.as_other<Custom>(), 4) << std::endl;
    }
    else
    {
        std::cout << "Fail\n";
    }
    
}

void test_confusion()
{
    auto l1 = cjson::List("12r3\r\n\t", -454, nullptr, false, true, 0.156);
    auto d = cjson::Dict();
    Custom c(32, false, "Cxk", { "Sing","Dump","Rap" });
    d["player"] = c;
    d["zt44yh3"] = l1;

    auto json = cjson::dumps(d, 4);
    std::cout << json << std::endl;

    auto obj = cjson::loads(json);
    std::cout << cjson::dumps(obj.as_dict()) << std::endl;
}

void test_from_large_file()
{
    try
    {
        auto obj = cjson::loads(std::move(file_view::StreamView("test_data.json", true)));
        std::cout << obj.as_dict()["data"].as_list()[13].as_dict() << std::endl;
    }
    catch (const file_view::StreamError& e)
    {
        std::cerr << e.what() << std::endl;
    }
    catch (const cjson::exceptions::CommonException& e)
    {
        std::cerr << e.what() << std::endl;
    }
    catch (const cjson::exceptions::JValue& e)
    {
        std::cerr << e.what() << std::endl;
    }
}

int main()
{
    cjson::register_json_interpreter<Custom>(dump_custom, load_custom);

    std::cout << "Test list:\n";
    test_list();
    std::cout << "Test dict:\n";
    test_dict();
    std::cout << "Test nested list:\n";
    test_nested_list();
    std::cout << "Test nested dict:\n";
    test_nested_dict();
    std::cout << "Test confusion list and dict:\n";
    test_confusion_list_and_dict1();
    std::cout << "Test confusion list and dict:\n";
    test_confusion_list_and_dict2();
    std::cout << "Test custom:\n";
    test_custom();
    std::cout << "Test confusion:\n";
    test_confusion();

    //test_from_large_file();
    return 0;
}
