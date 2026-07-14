function output_frames = extract_transformation_frames(initial_depth, ...
    final_depth, snap_frames)

output_frames = zeros(size(initial_depth,1), ...
                      size(initial_depth,2), ...
                      size(snap_frames,1));

counter = 1;

current_depth = initial_depth;

last_snap_index = snap_frames(size(snap_frames,2));

for i = 1:last_snap_index
    current_depth = current_depth + (final_depth - current_depth) * 0.1;
    
    if i == snap_frames(counter)
        output_frames(:,:,counter) = current_depth;
        counter = counter + 1;
    end
end
                  
end