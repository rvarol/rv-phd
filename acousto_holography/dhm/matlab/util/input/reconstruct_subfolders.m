function reconstruct_subfolders(path,extension,file_series)
    D = dir;
    for k = 3:length(D)
        currD = D(k).name;
        cd(currD)

        reconstruct_current_folder(strcat(path,D(k).name,'.',extension),file_series);

        cd('..')
    end
end
