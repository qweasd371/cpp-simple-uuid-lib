#ifndef UUID_LIB_HEADER
#define UUID_LIB_HEADER

#include <string>
#include <random>
#include <ostream>
#include <algorithm>

namespace uuid_lib {
    constexpr char hex[16]{'0', '1', '2', '3', '4', '5', '6', '7', '8', '9', 'a', 'b', 'c', 'd', 'e', 'f'};

    struct uuid_data {
        uuid_data() = default;

        explicit uuid_data(const char data[32]) {
            std::copy(data, data+32, this->data);
        }

        char *data = new char[32];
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

        ~uuid_data() {
            delete[] data;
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
            char data[32]{};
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
