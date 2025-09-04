//#include <iostream>
//#include <string>
//#include <random>
//#include <vector>
//#include <map>
//#include <ctime>
//#include <cstdlib>
//#include <fstream>
//
//std::string generate_random_json_array(int depth);
//std::string generate_random_string(size_t length);
//double generate_random_number();
//bool generate_random_bool();
//std::string generate_random_json_value(int depth = 0);
//std::string generate_random_json_object(int depth);
//
//// 生成随机字符串
//std::string generate_random_string(size_t length)
//{
//    static const char alphanum[] =
//        "0123456789"
//        "ABCDEFGHIJKLMNOPQRSTUVWXYZ"
//        "abcdefghijklmnopqrstuvwxyz";
//
//    std::string random_string;
//    random_string.reserve(length);
//
//    std::random_device rd;
//    std::mt19937 gen(rd());
//    std::uniform_int_distribution<> dis(0, sizeof(alphanum) - 2);
//
//    for (size_t i = 0; i < length; ++i) {
//        random_string += alphanum[dis(gen)];
//    }
//
//    return random_string;
//}
//
//// 生成随机数值
//double generate_random_number()
//{
//    std::random_device rd;
//    std::mt19937 gen(rd());
//    std::uniform_real_distribution<> dis(-1000.0, 1000.0);
//    return dis(gen);
//}
//
//// 生成随机布尔值
//bool generate_random_bool()
//{
//    std::random_device rd;
//    std::mt19937 gen(rd());
//    std::uniform_int_distribution<> dis(0, 1);
//    return dis(gen) == 1;
//}
//
//// 生成随机JSON值
//std::string generate_random_json_value(int depth/* = 0*/)
//{
//    std::random_device rd;
//    std::mt19937 gen(rd());
//    std::uniform_int_distribution<> dis(0, 4);
//
//    int type = dis(gen);
//
//    // 控制嵌套深度，避免太深
//    if (depth > 3) {
//        type = std::min(type, 2); // 只生成基本类型
//    }
//
//    switch (type) {
//    case 0: // 字符串
//        return "\"" + generate_random_string(10 + depth * 5) + "\"";
//    case 1: // 数字
//        return std::to_string(generate_random_number());
//    case 2: // 布尔值
//        return generate_random_bool() ? "true" : "false";
//    case 3: // 数组
//        return generate_random_json_array(depth + 1);
//    case 4: // 对象
//        return generate_random_json_object(depth + 1);
//    default:
//        return "null";
//    }
//}
//
//// 生成随机JSON数组
//std::string generate_random_json_array(int depth)
//{
//    std::random_device rd;
//    std::mt19937 gen(rd());
//    std::uniform_int_distribution<> dis(1, 5);
//
//    int size = dis(gen);
//    std::string array = "[";
//
//    for (int i = 0; i < size; ++i) {
//        array += generate_random_json_value(depth);
//        if (i < size - 1) {
//            array += ",";
//        }
//    }
//
//    array += "]";
//    return array;
//}
//
//// 生成随机JSON对象
//std::string generate_random_json_object(int depth)
//{
//    std::random_device rd;
//    std::mt19937 gen(rd());
//    std::uniform_int_distribution<> dis(3, 8);
//
//    int size = dis(gen);
//    std::string object = "{";
//
//    for (int i = 0; i < size; ++i) {
//        object += "\"" + generate_random_string(5 + i) + "\":";
//        object += generate_random_json_value(depth);
//        if (i < size - 1) {
//            object += ",";
//        }
//    }
//
//    object += "}";
//    return object;
//}
//
//// 生成不小于4KB的JSON字符串
//std::string generate_large_json(size_t target_size = 4 * 1024)
//{
//    std::string json;
//
//    // 生成基础JSON结构
//    json = "{\n";
//    json += "  \"metadata\": {\n";
//    json += "    \"generatedAt\": " + std::to_string(std::time(nullptr)) + ",\n";
//    json += "    \"purpose\": \"JSON parser testing\",\n";
//    json += "    \"targetSize\": " + std::to_string(target_size) + "\n";
//    json += "  },\n";
//    json += "  \"data\": [\n";
//
//    // 添加数据直到达到目标大小
//    while (json.size() < target_size) {
//        json += "    " + generate_random_json_object(0);
//
//        // 如果不是最后一个元素，添加逗号
//        if (json.size() < target_size - 100) { // 预留空间给结束部分
//            json += ",\n";
//        }
//        else {
//            json += "\n";
//            break;
//        }
//    }
//
//    // 结束JSON
//    json += "  ]\n";
//    json += "}\n";
//
//    return json;
//}
//
//int main()
//{
//    // 生成JSON
//    std::string json = generate_large_json(1024*1024 * 80);  // 80MB
//
//    //// 输出JSON和大小信息
//    //std::cout << "Generated JSON size: " << json.size() << " bytes ("
//    //    << (json.size() / 1024.0) << " KB)" << std::endl;
//
//     //将JSON保存到文件
//     std::ofstream out("test_data.json");
//     out << json;
//     out.close();
//
//    // 或者直接输出到控制台（对于大文件可能不适用）
//    // std::cout << json << std::endl;
//
//    return 0;
//}