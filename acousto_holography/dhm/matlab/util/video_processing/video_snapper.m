v = VideoReader('04_Empty.avi');

means = [];

for i = 1:v.NumberOfFrames
    fr = read(v,i);
    means = [means mean2(fr)];
end
%%
v = VideoReader('06_BloodCells.avi');

frame_indices = [1183 1227 1261 1288];% 1337 1369 1383 1407 1431 1459 1480];

frames = zeros(640,640,size(frame_indices,2));

for i = 1:size(frame_indices,2)
    frame = read(v,frame_indices(i));
    frames(:,:,i) = frame(:,:,1);
end
%%
v = VideoReader('06_BloodCells.avi');

step_size = 50

for start_indice = 1000:step_size:1500
    frame_indices = [];
    for i = 0:1:18
        frame_indices = [frame_indices start_indice+step_size*i];
    end
    
    frames = zeros(640,640,size(frame_indices,2));

    for j = 1:size(frame_indices,2)
        frame = read(v,frame_indices(i));
        frames(:,:,i) = frame(:,:,1);
    end
    
    [thickness,amplitude] = analyze_machzehnder(frames,1,521,299792458);
    
    figure;
    mesh(thickness);
    colorbar;
    title('Thickness(um)');
end

%%
v = VideoReader('09_CancerCells.avi');

f1 = read(v,1);
f2 = read(v,2);

means = [];

for i = 3:v.NumberOfFrames
    fd = f2 - f1;
    means = [means mean2(fd)];
    f1 = f2;
    f2 = read(v,i);
end

%%
[pks, loc] = findpeaks(means,'MinPeakDistance',24);

phase_loc = [];
for i = 2:size(loc,2)
    phase_loc = [phase_loc loc(i)+floor((loc(i)-loc(i-1))/2)];
end

%%
figure;

batch_size = 40;

frames = zeros(1216,1920,size(frame_indices,2));

frame_indices = [];
for j = 1:batch_size-1
    frame_indices = [frame_indices phase_loc(j)];
end

for k = 1:size(frame_indices,2)
    frame = read(v,frame_indices(k));
    frames(:,:,k) = frame(:,:,1);
end

[thickness,amplitude] = analyze_machzehnder(frames,0.5,521e-2,299792458);

mesh(-thickness);
colorbar;
title('Thickness(um)');
    axis([0 1216 0 1920 -10 22])

%%

for i = 1:size(phase_loc,2)-batch_size
    frame_indices = [];
    for j = 0:batch_size-1
        frame_indices = [frame_indices phase_loc(i+j)]
    end
    %frame_indices = [phase_loc(i) phase_loc(i+1) phase_loc(i+2) phase_loc(i+3)];

    frames = zeros(1216,1920,size(frame_indices,2));

    for k = 1:size(frame_indices,2)
        frame = read(v,frame_indices(k));
        frames(:,:,k) = frame(:,:,1);
    end
    
    [thickness,amplitude] = analyze_machzehnder(frames,0.5,521e-2,299792458);
    
    mesh(-thickness);
    colorbar;
    title('Thickness(um)');
    axis([0 1216 0 1920 -10 22])
    saveas(gcf,strcat('output06_',sprintf('%.2d',i),'.tif'));
end
%%
vw = VideoWriter('output09_animation.avi'); %create the video object
vw.FrameRate = 5;
open(vw); %open the file for writing
for i=1:119 %where N is the number of images
  I = imread(strcat('output06_',sprintf('%.2d',i),'.tif')); %read the next image
  writeVideo(vw,I); %write the image to file
end
close(vw); %close the file
%%
for i = 1:size(phase_loc,2)
    frame = read(v,phase_loc(i));
    imwrite(frame,strcat('frame',num2str(i,'%02.f'),'.tif'));
end