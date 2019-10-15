# vim: ft=python

import os
import shutil
import glob

# Source directory.
src_dir = 'src'
lib_dir = 'lib'

# Environment variables.
env = Environment()

if ARGUMENTS.get('verbose') != '1':
    env.Append(
        ARCOMSTR = "\033[32mArchiving `\033[39;1m$TARGET\033[32;21;24m'\033[0m",
        RANLIBCOMSTR = "\033[32mMaking library `\033[39;1m$TARGET\033[32;21;24m'\033[0m",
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
headers = []
for dir in [x[0] for x in os.walk(src_dir)]:
    sources += Glob(dir + '/*.cpp')
    headers += glob.glob(dir + '/*.hpp')
    headers += glob.glob(dir + '/*.h')

# Compiler flags.
flags  = ' -Wall'

if ARGUMENTS.get('build') != 'release':
    flags += ' -g -rdynamic'
else:
    flags += ' -O3 -DNDEBUG'

flags += ' -std=c11'
flags += ' -I' + src_dir
flags += ' -isystem' + lib_dir
flags += ' -fdiagnostics-color'

namespace = ARGUMENTS.get('namespace')
if namespace:
    flags += ' -Dtgal=' + namespace

if ARGUMENTS.get('shared') == '1':
    # Make shaded library.
    env.SharedLibrary('tgal', sources, parse_flags = flags)
else:
    # Make static library.
    env.StaticLibrary('tgal', sources, parse_flags = flags)

# try:
#     shutil.rmtree('./include')
#     os.mkdir('./include')
# except FileNotFoundError:
#     pass
# except FileExistsError:
#     pass
# 
# if (namespace):
#     print('Making headers')
#     for header in headers:
#         dst = './include/' + header[len(src_dir) + 1:]
#         os.makedirs(os.path.dirname(dst), exist_ok=True)
#         shutil.copyfile(header, dst)
#         # Replacing namespace
#         with open(dst) as f:
#             res = f.read().replace('tgal', namespace)
#         with open(dst, 'w') as f:
#             f.write(res)
