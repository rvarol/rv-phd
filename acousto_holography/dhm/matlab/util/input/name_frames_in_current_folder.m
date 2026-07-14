function name_frames_in_current_folder()
    files = dir('.');
    
    mkdir('tmp');
    
    name_indice = 1;
    
    for a = 1:size(files,1)
        if ~strcmp(files(a).name,'.') && ~strcmp(files(a).name,'..') && ~strcmp(files(a).name,'tmp')
            movefile(files(a).name,strcat('./tmp/frame',num2str(name_indice,'%02.f'),'.tif'));
            name_indice = name_indice + 1;
        end
    end
end

