# Simone Castagna - 2186370
# Configurazione e compilazione del progetto sulla discesa del gradiente.

cmake_minimum_required(VERSION 3.16)
project(ProgettoFinale LANGUAGES CXX)

# Utilizzo dello standard C++11 senza estensioni del compilatore.
set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Ricerca delle librerie per la visualizzazione grafica.
find_package(OpenGL REQUIRED)
find_package(glfw3 3.3 CONFIG REQUIRED)

# Header del progetto e della libreria header-only ExprTk.
include_directories(
    include
    extern/include
)

# Creazione dell'eseguibile.
add_executable(gradient_descent
    src/main.cpp
    src/ParsedFunction.cpp
    src/GradientDescent.cpp
    src/SurfaceMesh.cpp
    src/Viewer.cpp
)

# Ottimizzazione richiesta dalla consegna.
target_compile_options(gradient_descent PRIVATE -O2)

# Collegamento delle librerie grafiche.
target_link_libraries(gradient_descent PRIVATE glfw OpenGL::GL)