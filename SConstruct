#!/usr/bin/env python
import os
import sys

from methods import print_error


libname = "TheoraGdextension"
projectdir = "project"

localEnv = Environment(tools=["default"], PLATFORM="")

# Build profiles can be used to decrease compile times.
# You can either specify "disabled_classes", OR
# explicitly specify "enabled_classes" which disables all other classes.
# Modify the example file as needed and uncomment the line below or
# manually specify the build_profile parameter when running SCons.

# localEnv["build_profile"] = "build_profile.json"

customs = ["custom.py"]
customs = [os.path.abspath(path) for path in customs]

opts = Variables(customs, ARGUMENTS)
opts.Update(localEnv)

Help(opts.GenerateHelpText(localEnv))

env = localEnv.Clone()

if not (os.path.isdir("godot-cpp") and os.listdir("godot-cpp")):
    print_error("""godot-cpp is not available within this folder, as Git submodules haven't been initialized.
Run the following command to download godot-cpp:

    git submodule update --init --recursive""")
    sys.exit(1)

env = SConscript("godot-cpp/SConstruct", {"api_version": 4.5, "env": env, "customs": customs})

# Set standard requirements (see https://github.com/godotengine/godot/blob/master/SConstruct#L915)
# These are added automatically by Godot, but since this is a GDExtension, we need to add them manually
if env.get("is_msvc", False):
    env.Prepend(CFLAGS=["/std:c17"])
    env.Prepend(CXXFLAGS=["/std:c++17"])
    env.Prepend(CCFLAGS=["/permissive-"])
    env.Prepend(CXXFLAGS=["/Zc:__cplusplus"])
else:
    env.Prepend(CFLAGS=["-std=gnu17"])
    env.Prepend(CXXFLAGS=["-std=gnu++17"])

# Add instruction sets for architecture-specific optimizations (see https://github.com/godotengine/godot/blob/master/SConstruct#L798)
# These are added automatically by Godot, but since this is a GDExtension, we need to add them manually
if env["arch"] == "x86_64":
    if env.get("is_msvc", False):
        env.Append(CCFLAGS=["/d2archSSE42"])
    else:
        env.Append(CCFLAGS=["-msse4.2", "-mpopcnt"])
elif env["arch"] == "x86_32":
    if env.get("is_msvc", False):
        env.Append(CCFLAGS=["/arch:SSE2"])
    else:
        env.Append(CCFLAGS=["-msse2", "-mfpmath=sse", "-mstackrealign"])

env.Append(CPPPATH=[
    "src/",
    "src/editor/",

    # LIBOGG INCLUDES:
    "#thirdparty/libogg/",

    # LIBVORBIS INCLUDES:
    "#thirdparty/libvorbis/",

    # LIBTHEORA INCLUDES:
    "#thirdparty/libtheora/",
    "#thirdparty/libtheora/include/",

    # MISC INCLUDES:
    "#thirdparty/misc/",
])

sources = Glob("src/*.cpp")
# if env["target"] == "editor":
#     sources += Glob("src/editor/*.cpp")

# LIBOGG SOURCES:
sources = (sources
    + Glob("#thirdparty/libogg/bitwise.c")
    + Glob("#thirdparty/libogg/framing.c")
)

# LIBVORBIS SOURCES:
sources = (sources
    # + Glob("#thirdparty/libvorbis/barkmel.c")
    + Glob("#thirdparty/libvorbis/bitrate.c")
    + Glob("#thirdparty/libvorbis/block.c")
    + Glob("#thirdparty/libvorbis/codebook.c")
    + Glob("#thirdparty/libvorbis/envelope.c")
    + Glob("#thirdparty/libvorbis/floor0.c")
    + Glob("#thirdparty/libvorbis/floor1.c")
    + Glob("#thirdparty/libvorbis/info.c")
    + Glob("#thirdparty/libvorbis/lookup.c")
    + Glob("#thirdparty/libvorbis/lpc.c")
    + Glob("#thirdparty/libvorbis/lsp.c")
    + Glob("#thirdparty/libvorbis/mapping0.c")
    + Glob("#thirdparty/libvorbis/mdct.c")
    + Glob("#thirdparty/libvorbis/psy.c")
    # + Glob("#thirdparty/libvorbis/psytune.c")
    + Glob("#thirdparty/libvorbis/registry.c")
    + Glob("#thirdparty/libvorbis/res0.c")
    + Glob("#thirdparty/libvorbis/sharedbook.c")
    + Glob("#thirdparty/libvorbis/smallft.c")
    + Glob("#thirdparty/libvorbis/synthesis.c")
    # + Glob("#thirdparty/libvorbis/tone.c")
    + Glob("#thirdparty/libvorbis/vorbisfile.c")
    + Glob("#thirdparty/libvorbis/window.c")
)
# if env["target"] == "editor":
#     sources = (sources
#         + Glob("#thirdparty/libvorbis/analysis.c")
#         + Glob("#thirdparty/libvorbis/vorbisenc.c")
#     )

# LIBTHEORA SOURCES:
sources = (sources
    + Glob("#thirdparty/libtheora/lib/bitpack.c")
    + Glob("#thirdparty/libtheora/lib/decinfo.c")
    + Glob("#thirdparty/libtheora/lib/decode.c")
    + Glob("#thirdparty/libtheora/lib/dequant.c")
    + Glob("#thirdparty/libtheora/lib/fragment.c")
    + Glob("#thirdparty/libtheora/lib/huffdec.c")
    + Glob("#thirdparty/libtheora/lib/idct.c")
    + Glob("#thirdparty/libtheora/lib/info.c")
    + Glob("#thirdparty/libtheora/lib/internal.c")
    + Glob("#thirdparty/libtheora/lib/quant.c")
    + Glob("#thirdparty/libtheora/lib/state.c")
)
# if env["target"] == "editor":
#     env.Append(CPPDEFINES=["ENABLE_MOVIE_WRITER_THEORA_EXT"])
#     sources = (sources
#         + Glob("#thirdparty/libtheora/lib/analyze.c")
#         + Glob("#thirdparty/libtheora/lib/encfrag.c")
#         + Glob("#thirdparty/libtheora/lib/encinfo.c")
#         + Glob("#thirdparty/libtheora/lib/encode.c")
#         + Glob("#thirdparty/libtheora/lib/enquant.c")
#         + Glob("#thirdparty/libtheora/lib/fdct.c")
#         + Glob("#thirdparty/libtheora/lib/huffenc.c")
#         + Glob("#thirdparty/libtheora/lib/mathops.c")
#         + Glob("#thirdparty/libtheora/lib/mcenc.c")
#         + Glob("#thirdparty/libtheora/lib/rate.c")
#         + Glob("#thirdparty/libtheora/lib/tokenize.c")
#     )

# Add architecture-specific optimizations (see https://github.com/godotengine/godot-cpp/blob/master/tools/godotcpp.py#L182)
if env["arch"] in ["x86_32", "x86_64"]:
    if env.get("is_msvc", False):
        sources = (sources
            + Glob("#thirdparty/libtheora/lib/x86_vc/mmxfrag.c")
            + Glob("#thirdparty/libtheora/lib/x86_vc/mmxidct.c")
            + Glob("#thirdparty/libtheora/lib/x86_vc/mmxstate.c")
            + Glob("#thirdparty/libtheora/lib/x86_vc/x86cpu.c")
            + Glob("#thirdparty/libtheora/lib/x86_vc/x86state.c")
        )
        # if env["target"] == "editor":
        #     sources = (sources
        #         + Glob("#thirdparty/libtheora/lib/x86_vc/mmxencfrag.c")
        #         + Glob("#thirdparty/libtheora/lib/x86_vc/mmxfdct.c")
        #         + Glob("#thirdparty/libtheora/lib/x86_vc/x86enc.c")
        #     )
    else:
        env.Append(CPPDEFINES=["OC_X86_ASM"])
        sources = (sources
            + Glob("#thirdparty/libtheora/lib/x86/mmxfrag.c")
            + Glob("#thirdparty/libtheora/lib/x86/mmxidct.c")
            + Glob("#thirdparty/libtheora/lib/x86/mmxstate.c")
            + Glob("#thirdparty/libtheora/lib/x86/sse2idct.c")
            + Glob("#thirdparty/libtheora/lib/x86/x86cpu.c")
            + Glob("#thirdparty/libtheora/lib/x86/x86state.c")
        )
        # if env["target"] == "editor":
        #     sources = (sources
        #         + Glob("#thirdparty/libtheora/lib/x86/mmxencfrag.c")
        #         + Glob("#thirdparty/libtheora/lib/x86/mmxfdct.c")
        #         + Glob("#thirdparty/libtheora/lib/x86/sse2encfrag.c")
        #         + Glob("#thirdparty/libtheora/lib/x86/sse2fdct.c")
        #         + Glob("#thirdparty/libtheora/lib/x86/x86enc.c")
        #         + Glob("#thirdparty/libtheora/lib/x86/x86enquant.c")
        #     )

if env["target"] in ["editor", "template_debug"]:
    try:
        doc_data = env.GodotCPPDocData("src/gen/doc_data.gen.cpp", source=Glob("src/doc_classes/*.xml"))
        sources.append(doc_data)
    except AttributeError:
        print("Not including class reference as we're targeting a pre-4.3 baseline.")

# .dev doesn't inhibit compatibility, so we don't need to key it.
# .universal just means "compatible with all relevant arches" so we don't need to key it.
suffix = env['suffix'].replace(".dev", "").replace(".universal", "")

lib_filename = "{}{}{}{}".format(env.subst('$SHLIBPREFIX'), libname, suffix, env.subst('$SHLIBSUFFIX'))

library = env.SharedLibrary(
    "bin/{}/{}".format(env['platform'], lib_filename),
    source=sources,
)

copy = env.Install("{}/addons/TheoraGdextension/bin/{}/".format(projectdir, env["platform"]), library)

default_args = [library, copy]
Default(*default_args)
