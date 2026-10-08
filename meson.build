project(
        'PC1T-Projekt-12',
        ['cpp'],
        version: run_command('git', 'rev-parse', '--short', 'HEAD').stdout().strip(),
        subproject_dir: 'deps',
)

sources = []
subdir('src')
gmp = dependency('gmp')
executable(
        'projekt',
        'main.cpp',
        sources,
        dependencies: [gmp],
)
meson.add_postconf_script('mv', 'compile_commands.json', meson.project_source_root())
