#include "../include/uuidlib.hpp"

uuid_lib::uuid_data::uuid_data(const std::array<char, 32>& data) {
    this->data = data;
}
uuid_lib::uuid_data::uuid_data(const uuid_data& other) {
    data = other.get_raw_data();
}

uuid_lib::uuid_data &uuid_lib::uuid_data::operator=(const uuid_data &other) {
    if (this != &other) {
        data = other.get_raw_data();
    }
    return *this;
}

uuid_lib::uuid_data &uuid_lib::uuid_data::operator=(uuid_data &&other) noexcept {
    if (this != &other) {
        data = other.get_raw_data();
        other.reset();
    }
    return *this;
}

[[nodiscard]] std::array<char, 32> uuid_lib::uuid_data::get_raw_data() const {
    return data;
}

void uuid_lib::uuid_data::reset() {
    data = std::array<char, 32>();
}

[[nodiscard]] std::string uuid_lib::uuid_data::get_string(const char sep) const {
    std::string result;
    for (unsigned char i = 0; i < 32; i++) {
        if (i == 8 || i == 12 || i == 16 || i == 20) {
            result.push_back(sep);
        }

        result.push_back(data[i]);
    }
    return result;
}

uuid_lib::uuid_data::operator std::string() const {
    return get_string();
}

std::ostream& uuid_lib::operator<<(std::ostream& stream, const uuid_lib::uuid_data& object) {
    stream << object.get_string();
    return stream;
}

[[nodiscard]] uuid_lib::uuid_data uuid_lib::uuid_generator::generate_v4() const {
    std::array<char, 32> data{};
    for (unsigned char index = 0; index < 32; index++) {
        if (index == 12) {
            data[index] = '4';
        }
        else if (index == 16) {
            data[16] = hex[(dist16(dct) & 3) | 8];
        }
        else {
            data[index] = hex[dist16(dct)];
        }
    }
    return {data};
}
