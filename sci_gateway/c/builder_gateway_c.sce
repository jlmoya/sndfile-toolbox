// ====================================================================
// Copyright DIGITEO 2009 - Allan CORNET
// ====================================================================

if getos() == "Windows" then
  // to manage long pathname
  includes_src_c = "-I""" + get_absolute_file_path("builder_gateway_c.sce") + "../../thirdparty/include""";
else
  includes_src_c = "-I" + get_absolute_file_path("builder_gateway_c.sce") + "../../thirdparty/include";
end

WITHOUT_AUTO_PUTLHSVAR = %t;

functions_table = [
	"sfversion"               ,"sci_sfversion";
	"sfread"                  ,"sci_sfread";
	"sfgetstring"             ,"sci_sfgetstring";
	"sfsetstring"             ,"sci_sfsetstring";
	"sfsetbroadcastinfo"      ,"sci_sfsetbroadcastinfo";
	"sfgetbroadcastinfo"      ,"sci_sfgetbroadcastinfo";
	"sfwrite"                 ,"sci_sfwrite";
	"sfsupportedformat"       ,"sci_sfsupportedformat"];

functions_files = ["sci_sfversion.c", ..
                   "sci_sfread.c", ..
                   "sci_sfwrite.c", ..
                   "sci_sfgetstring.c", ..
                   "sci_sfsetstring.c", ..
                   "sci_sfgetbroadcastinfo.c", ..
                   "sci_sfsetbroadcastinfo.c", ..
                   "sci_sfsupportedformat.c"];

dynlibname      = "../../thirdparty/lib/libsndfile-1";
if fileinfo( get_absolute_file_path("builder_gateway_c.sce") + dynlibname ) == [] then
  if getos() == "Windows" then
    if win64() then 
      dynlibname = "../../thirdparty/win64/libsndfile-1";
    else
      dynlibname = "../../thirdparty/win32/libsndfile-1";
    end
  else
    if getos() == "Darwin" then
      dynlibname = "../../thirdparty/macosx/libsndfile-1";
    else
      if getos() == "Linux" then
        [v, opts] = getversion();
        is32Bit = (find(opts, "x86") <> []);
        clear v; clear opts;
        if is32Bit then
          dynlibname = "../../thirdparty/linux32/libsndfile-1";
        else
          dynlibname = "../../thirdparty/linux64/libsndfile-1";        
        end
      end
    end
  end
end

tbx_build_gateway("sndfile_c", functions_table, functions_files, ..
                  get_absolute_file_path("builder_gateway_c.sce"), ..
                  dynlibname, "", includes_src_c);

clear includes_src_c;
clear WITHOUT_AUTO_PUTLHSVAR;
clear tbx_build_gateway;
clear functions_table;
clear functions_files;
clear dynlibname;
