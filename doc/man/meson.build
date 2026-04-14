# SPDX-FileCopyrightText: © 2019-2021 Alexandros Theodotou <alex@shitstudio.org>
# SPDX-License-Identifier: LicenseRef-ShitstudioLicense

if (not help2man.found ()) or os_windows or not get_option ('manpage')
  subdir_done ()
endif

manpage_h2m = configure_file (
  output: 'shitstudio.h2m',
  input: 'shitstudio.h2m.in',
  configuration: {
    'COPYRIGHT_NAME': copyright_name,
    'COPYRIGHT_YEARS': copyright_years,
    }
  )

manpage = custom_target (
  'manpage',
  input: manpage_h2m,
  output: 'shitstudio.1',
  depends: shitstudio_exe,
  command: [
    help2man,
    '-s',
    '1',
    '-N',
    '-i',
    '@INPUT@',
    '-o',
    '@OUTPUT@',
    '-n',
    'Shitstudio',
    '--version-string=Shitstudio ' + meson.project_version (),
    shitstudio_exe,
    ],
  install: get_option ('manpage'),
  install_dir: mandir,
  build_by_default: get_option ('manpage'),
  )

# gen completions
if os_gnu

  # fish
  fish_completion = custom_target (
    'fish-completion',
    output: 'shitstudio.fish',
    input: manpage,
    command: [
      gen_completions_sh, manpage.full_path (), 'fish',
      '@OUTPUT@',
      ],
    install: get_option ('completions'),
    install_dir: datadir / 'fish/vendor_completions.d',
    build_by_default: get_option ('completions'))

  # bash
  bash_completion = custom_target (
    'bash-completion',
    output: 'shitstudio',
    input: manpage,
    depends: fish_completion,
    command: [
      gen_completions_sh, manpage.full_path (), 'bash',
      '@OUTPUT@',
      ],
    install: get_option ('completions'),
    install_dir: datadir / 'bash-completion/completions',
    build_by_default: get_option ('completions'))

  # skip zsh completion for now - causes errors
  # with old bash versions
  if false
    zsh_completion = custom_target (
      'zsh-completion',
      output: '_shitstudio',
      input: manpage,
      depends: fish_completion,
      command: [
        gen_completions_sh, manpage.full_path (), 'zsh',
        '@OUTPUT@',
        ],
      install: get_option ('completions'),
      install_dir: datadir / 'zsh/site-functions',
      build_by_default: get_option ('completions'))
  endif
endif

run_target (
  'build-manpage',
  command: [
    'echo',
    'Manpage built',
    ],
  depends: manpage,
  )
