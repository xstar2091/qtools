#pragma once

#include <cstdint>
#include <string>

namespace tags::domain {

// 纯粹的标签数据：只有字段，没有行为、没有框架依赖
struct Tag
{
    std::int64_t id = 0;
    std::string name;
    std::string color;
};

} // namespace tags::domain
