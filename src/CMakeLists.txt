add_library(uincampus_core
    version.cpp
    regles.cpp
    saisie.cpp
    calculs.cpp
    note.cpp
    ue.cpp
    etudiant.cpp
    promotion.cpp
    matricule.cpp
)

add_library(uin::core ALIAS uincampus_core)

target_include_directories(uincampus_core
    PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}/../include
        ${CMAKE_CURRENT_BINARY_DIR}/generated
)

target_link_libraries(uincampus_core
    PUBLIC uincampus_options
)
