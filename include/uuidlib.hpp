#ifndef UUID_LIB_HEADER
#define UUID_LIB_HEADER

#include <string>
#include <random>
#include <ostream>
#include <algorithm>
#include <array>
#include <duthomhas/csprng.hpp>

namespace uuid_lib {
    constexpr char hex[16]{'0', '1', '2', '3', '4', '5', '6', '7', '8', '9', 'a', 'b', 'c', 'd', 'e', 'f'};

    class uuid_data;
    std::ostream& operator<<(std::ostream& stream, const uuid_data& object);

    class uuid_data {
    private:
        std::array<char, 32> data{};
    public:
        uuid_data() = default;

        uuid_data(const std::array<char, 32>& data);

        uuid_data(const uuid_data& other);

        uuid_data& operator=(const uuid_data& other);

        uuid_data& operator=(uuid_data&& other) noexcept;

        [[nodiscard]] std::array<char, 32> get_raw_data() const;

        void reset() ;

        [[nodiscard]] std::string get_string(char sep = '-') const ;

        explicit operator std::string() const ;

        friend std::ostream& operator<<(std::ostream& stream, const uuid_data& object) ;
    };

    class uuid_generator {
    private:
        duthomhas::csprng dct;
        std::uniform_int_distribution<unsigned char> dist16{0, 15};
    public:
        uuid_generator() = default;
        [[nodiscard]] uuid_data generate_v4() ;
    };
}

#endif
