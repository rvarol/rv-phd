function [thickness,amplitude] = reconstruct_current_folder(filepath,file_series)
    frames = parse_framestream('.','',file_series,'','tiff');
    rec = analyze_machzehnder(double(frames),2,6.71,1.633);
    
    save(filepath,'rec');
    
    %size_x = 571;
    %step_x = size_x / 1920;

    %size_y = 362;
    %step_y = size_y / 1216;
    
    %surf2stl(filepath,step_x,step_x,rec);
    
    
    
    %display_depth(rec,[]);
    %view([-5 -2 10]);
    %saveas(gcf,filepath);
    %close(gcf);
end