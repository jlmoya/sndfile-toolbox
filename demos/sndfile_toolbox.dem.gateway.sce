// ====================================================================
// Copyright DIGITEO - 2009
// Allan CORNET
// This file is released into the public domain
// ====================================================================
demopath = get_absolute_file_path("sndfile_toolbox.dem.gateway.sce");

subdemolist = ["read sound file"             ,"read_snd_file.dem.sce"; ..
               "write sound file"            ,"write_snd_file.dem.sce" ];

subdemolist(:,2) = demopath + subdemolist(:,2);
// ====================================================================
