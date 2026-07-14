function [thickness,amplitude] = snap_from_video(filename,phase_pos,batch_size)
    v = VideoReader(filename);

    frame_indices = [];
    for j = 1:batch_size-1
        frame_indices = [frame_indices phase_pos(j)];
    end
    
    frames = zeros(1216,1920,size(frame_indices,2));

    for k = 1:size(frame_indices,2)
        frame = read(v,frame_indices(k));
        frames(:,:,k) = frame(:,:,1);
    end

    [thickness,amplitude] = analyze_machzehnder(frames,0.5,521e-2,299792458);
end

