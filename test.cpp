#include "cjson.h"
#include <iostream>
#include <vector>

int main()
{
    auto d = cjson::Dict();
    auto l = cjson::List("fesd", 156, -8879, 0.145469, -748.4854);
    d[3333] = l;
    d[-485] = cjson::List("frgr", "rgth", "fgh;l;p", "\t\r\n\x02\x54\x53\xcc\xff");
    auto d2 = cjson::Dict();
    d2["33dd"] = "g5rg";
    d2["yh6t"] = d;
    auto dl = cjson::dumps(d,4);
    auto ll = std::any_cast<cjson::Dict>(cjson::loads(dl));

    //std::cout << dl << std::endl;
    std::cout << ll << std::endl;

    return 0;
}
