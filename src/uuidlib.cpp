#include <uuidlib.hpp>

uuid_lib::uuid_data::uuid_data(const unsigned __int128 data) {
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

[[nodiscard]] unsigned __int128 uuid_lib::uuid_data::get_raw_data() const {
    return data;
}

void uuid_lib::uuid_data::reset() {
    data = 0;
}

[[nodiscard]] std::string uuid_lib::uuid_data::get_string(const char sep) const {
    std::string result;
    unsigned __int128 copy = data;
    for (unsigned char i = 0; i < 32; i++) {
        if (i == 8 || i == 12 || i == 16 || i == 20) {
            result.push_back(sep);
        }

        result.push_back(hex[copy & 0b1111]);
        copy >>= 4;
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

[[nodiscard]] uuid_lib::uuid_data uuid_lib::uuid_generator::generate_v4() {
    unsigned __int128 data = 0;
    for (unsigned char index = 0; index < 32; index++) {
        data <<= 4;
        if (index == 19) {
            data += 4;
        }
        else if (index == 15) {
            data += (dist16(dct) & 3) | 8;
        }
        else {
            data += dist16(dct);
        }
    }
    return {data};
}

