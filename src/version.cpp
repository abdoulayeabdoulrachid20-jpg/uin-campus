#include "uincampus/version.hpp"
#include "uincampus/config.hpp" // généré par CMake

#include <format>
#include <string>
#include <string_view>

namespace uin {

namespace {

std::string compilateur() {
    // Clang définit aussi _GNUC_ : il doit être testé en premier.
#if defined(_clang_)
    return std::format("Clang {}.{}.{}", _clang_major, __clang_minor_,
                       _clang_patchlevel_);
#elif defined(_GNUC_)
    return std::format("GCC {}.{}.{}", _GNUC, __GNUC_MINOR_,
                       _GNUC_PATCHLEVEL_);
#elif defined(_MSC_VER)
    return std::format("MSVC {}", _MSC_VER);
#else
    return "compilateur inconnu";
#endif
}

} // namespace

std::string_view version() {
    return config::version;
}

std::string informationsConstruction() {
    const std::string_view configuration =
        config::typeConstruction.empty() ? std::string_view{"multi-configuration"}
                                         : config::typeConstruction;

    return std::format("{} {} - {} - C++ ({}) - {}",
                       config::nomProjet, config::version, compilateur(),
                       __cplusplus, configuration);
}

} // namespace uin