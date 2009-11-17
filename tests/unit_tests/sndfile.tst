atomsLoad("sndfile_toolbox");

filename_ref            = pathconvert(atomsGetLoadedPath("sndfile_toolbox") + "/tests/unit_tests/wav_16.wav",%f);
filename_dst            = pathconvert(TMPDIR + "/created_wav_16.wav",%F);

[data, samplerate, fmt] = sfread(filename_ref);

if size(data,'*') <> 147254 then pause,end
if samplerate <> 44100 then pause,end
if fmt <> 'wav-int16' then pause,end

sfwrite(filename_dst,data,samplerate,fmt);
if ~isfile(filename_dst) then pause,end

