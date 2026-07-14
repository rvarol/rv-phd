function frames = readFramesFromVideo(filename,frame_indices)

v = VideoReader(filename);

frame_count = size(frame_indices,2);

frames = zeros(v.Height,v.Width,3,frame_count);

for i = 1:frame_count
    v.CurrentTime = frame_indices(i) * (1/v.FrameRate);
    
    frames(:,:,:,i) = readFrame(v);
end

end