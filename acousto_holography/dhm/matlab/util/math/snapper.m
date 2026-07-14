files = dir('.');

for a = 1:size(files,1)
    if ~strcmp(files(a).name,'.') && ~strcmp(files(a).name,'..')
        ns = split(files(a).name,'-');
        files(a).name
        movefile(files(a).name,strcat(char(ns(4)),'.tif'));
    end
end
%%
files = dir('.');

for a = 1:size(files,1)
    if ~strcmp(files(a).name,'.') && ~strcmp(files(a).name,'..')
        copypath = strcat(files(a).name,'/*.tif');
        movefile(copypath,'.')
    end
end