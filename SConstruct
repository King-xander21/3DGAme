#!/usr/bin/env python
import os
import sys

env = SConscript("godot-cpp/SConstruct")

# Add source files
env.Append(CPPPATH=["src/"])
sources = Glob("src/*.cpp")

# Define the library name and target path
library = env.SharedLibrary(
    target="demo/bin/libgdexample{}{}".format(
        env["suffix"], 
        env["SHLIBSUFFIX"]
    ),
    source=sources,
)

Default(library)