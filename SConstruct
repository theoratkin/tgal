# vim: ft=python

import os

# Source directory.
src_dir = 'src'
lib_dir = 'lib'

# Environment variables.
env = Environment(
    CXXCOMSTR = "\033[32mCompiling `\033[39;1m$TARGET\033[32;21;24m'\033[0m",
    LINKCOMSTR = "\033[36mLinking `\033[39;1m$TARGET\033[36;21;24m'\033[0m"
)

# Libraries
env.Append(LIBS = [
    'SDL2',
    'SDL2_image',
    'GL',
    'GLEW',
    'vulkan',
    'glslang',
    'SPIRV'
])

# Including all subdirectories recursively.
sources = []
for dir in [x[0] for x in os.walk(src_dir)]:
    sources += Glob(dir + '/*.cpp')

# Compiler flags.
flags  = ' -g -rdynamic -Wall'
flags += ' -std=c11'
flags += ' -I' + src_dir
flags += ' -isystem' + lib_dir
flags += ' -fdiagnostics-color'

# Compile program.
env.Program('ngal', sources, parse_flags = flags)
