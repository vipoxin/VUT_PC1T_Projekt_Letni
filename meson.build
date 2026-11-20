project(
        'PC1T-Projekt-12',
        ['c', 'cpp'],
        version: run_command('git', 'rev-parse', '--short', 'HEAD').stdout().strip(),
        subproject_dir: 'deps',
        default_options: ['c_std=c11', 'cpp_std=c++26'],
)

sources = []
subdir('src')

# Uses system mimalloc if present, otherwise falls back to deps/mimalloc.wrap
minalloc_dep = dependency('mimalloc')
executable(
        'projekt',
        'main.cpp',
        sources,
        dependencies: [minalloc_dep],
)
meson.add_postconf_script('mv', 'compile_commands.json', meson.project_source_root())
