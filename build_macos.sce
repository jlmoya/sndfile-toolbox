// ----------------------------------------------------------------------------
// sndfile_toolbox — macOS arm64 / Scilab 2027 build.
//
// Prerequisites:  brew install libsndfile gettext
//
// Audio file I/O via libsndfile. Instead of the bundled thirdparty/<os> tree, this
// links Homebrew's libsndfile; its codec chain (ogg/vorbis/FLAC/opus/mpg123/lame) is
// pulled in transitively by absolute /opt/homebrew path. The gateway resolves libsndfile's
// sf_* symbols at runtime (flat namespace), so etc/sndfile_toolbox.start link()s it on load.
//
// The standard builder.sce orchestrators (tbx_builder_gateway) are unstable on this Scilab
// build, so we exec the C gateway builder directly.
//
//   scilab-cli -nb -f build_macos.sce
//
// If a step reports a configure "C compiler cannot create executables", just re-run —
// that failure is intermittent on this toolchain.
// ----------------------------------------------------------------------------
ilib_verbose(1);
setenv("CPATH", "/opt/homebrew/opt/gettext/include");
setenv("LIBRARY_PATH", "/opt/homebrew/opt/gettext/lib:/opt/homebrew/lib/gcc/current/gcc/aarch64-apple-darwin25/16:/opt/homebrew/lib/gcc/current");
setenv("__USE_DEPRECATED_STACK_FUNCTIONS__", "YES");

root = get_absolute_file_path("build_macos.sce");

// [1/3] C gateway -> sci_gateway/c/libsndfile_c (links Homebrew libsndfile)
ie = execstr("exec(fullfile(root, ""sci_gateway"", ""c"", ""builder_gateway_c.sce""), -1)", "errcatch");
mprintf("[1/3] sci_gateway/c (sndfile_c) ierr=%d\n", ie);
if ie <> 0 then mprintf("      (configure can flake — re-run this script if so)\n"); end
// tbx_builder_gateway would normally emit this intermediate loader; write it ourselves.
mputl([ "sci_gateway_dir = get_absolute_file_path(""loader_gateway.sce"");" ; ..
        "exec(fullfile(sci_gateway_dir, ""c"", ""loader.sce""), -1);" ; "clear sci_gateway_dir;" ], ..
      fullfile(root, "sci_gateway", "loader_gateway.sce"));

// [2/3] macros
ie = execstr("tbx_build_macros(""sndfile_toolbox"", fullfile(root, ""macros""))", "errcatch");
mprintf("[2/3] macros                    ierr=%d\n", ie);

// [3/3] top-level loader.sce
ie = execstr("tbx_build_loader(""sndfile_toolbox"", root)", "errcatch");
mprintf("[3/3] loader                    ierr=%d\n", ie);

mprintf("\nDone. Load with:  exec(""%setc/sndfile_toolbox.start"")\n", root);
