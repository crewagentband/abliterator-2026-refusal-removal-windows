project('abliterator_2026', 'c', version : '1.0.0', default_options : ['c_std=c11', 'warning_level=1'])

c = meson.get_compiler('c')
deps = [dependency('threads')]

executable('abliterator_2026', 'bin/main.c', 'src/playlist.c', 'src/events.c', 'src/options.c', dependencies : deps, install : true)
