# cpp_std: first supported value wins (GCC/Clang: c++26, MSVC: c++latest)
project(
        'PC1T-Projekt-12',
        ['c', 'cpp'],
        version: run_command('git', 'rev-parse', '--short', 'HEAD').stdout().strip(),
        meson_version: '>=1.3.0',
        subproject_dir: 'deps',
        default_options: ['c_std=c11', 'cpp_std=c++26,c++26,c++latest'],
)

sources = []
subdir('src')
#fmt_dep = dependency('fmt')
fmt_dep = dependency('fmt', default_options: ['default_library=static'])
executable(
        'projekt',
        'main.cpp',
        sources,
        dependencies: [fmt_dep],
)
# 'mv' is not available on Windows
if build_machine.system() != 'windows'
        meson.add_postconf_script('mv', 'compile_commands.json', meson.project_source_root())
endif
