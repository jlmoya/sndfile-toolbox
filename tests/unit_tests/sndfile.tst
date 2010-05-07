// ====================================================================
// Allan CORNET
// DIGITEO 2010
// ====================================================================
// <-- JVM NOT MANDATORY -->
// ====================================================================
tlbxs = atomsGetInstalled();
if grep(tlbxs, 'sndfile_toolbox') <> [] then
  atomsLoad("sndfile_toolbox");
else
  root_path = getenv('TOOLBOX_SNDFILE_PATH','');
  if root_path <> '' then 
    exec(root_path + 'loader.sce'); 
  end 
end
// ====================================================================
filename_ref = pathconvert(sfgettlbxpath() + "tests/unit_tests/wav_16.wav",%f);
filename_dst = pathconvert(TMPDIR + "/created_wav_16.wav",%F);

[data, samplerate, fmt] = sfread(filename_ref);

if size(data,'*') <> 147254 then pause,end
if samplerate <> 44100 then pause,end
if fmt <> 'wav-int16' then pause,end

sfwrite(filename_dst,data,samplerate,fmt);
if ~isfile(filename_dst) then pause,end
// ====================================================================

