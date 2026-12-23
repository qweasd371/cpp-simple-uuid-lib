#ifndef UUID_LIB_HEADER
#define UUID_LIB_HEADER

#include <string>
#include <random>
#include <ostream>
#include <algorithm>
#include <array>

namespace uuid_lib {
    constexpr char hex[16]{'0', '1', '2', '3', '4', '5', '6', '7', '8', '9', 'a', 'b', 'c', 'd', 'e', 'f'};

    class uuid_data {
    private:
        std::array<char, 32> data{};
    public:
        uuid_data() = default;

        uuid_data(const std::array<char, 32>& data) {
            this->data = data;
        }

        uuid_data(const uuid_data& other) {
            data = other.get_raw_data();
        }

        uuid_data& operator=(const uuid_data& other) {
            if (this != &other) {
                data = other.get_raw_data();
            }
            return *this;
        }

        uuid_data& operator=(uuid_data&& other) noexcept {
            if (this != &other) {
                data = other.get_raw_data();
                other.reset();
            }
            return *this;
        }

        [[nodiscard]] std::array<char, 32> get_raw_data() const {
            return data;
        }

        void reset() {
            data = std::array<char, 32>();
        }

        [[nodiscard]] std::string get_string(const char sep = '-') const {
            std::string result;
            for (unsigned char i = 0; i < 32; i++) {
                if (i == 8 || i == 12 || i == 16 || i == 20) {
                    result.push_back(sep);
                }

                result.push_back(data[i]);
            }
            return result;
        }

        explicit operator std::string() const {
            return get_string();
        }
        friend std::ostream& operator<<(std::ostream& stream, const uuid_data& object) {
            stream << object.get_string();
            return stream;
        }
    };

    class uuid_generator {
    private:
        std::random_device rdm;
        mutable std::mt19937 dct{rdm()};
        mutable std::uniform_int_distribution<unsigned char> dist16{0, 15};
    public:
        uuid_generator() = default;
        [[nodiscard]] uuid_data generate_v4() const {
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
            return uuid_data(data);
        }
    };
}

#endif
