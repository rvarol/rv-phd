%% DEPTH MAP
%frames = parse_framestream('.','',2:5:249,'','tiff');
%I = analyze_machzehnder(double(frames),2,6.71,1.633);
I = rgb2gray(imread('BF 1-1_b0s0c0x0-1920y0-1080m0.tif'));

T = graythresh(I)
I_filter = I < T*255;

imshow(I .* uint8(I_filter));



%gmag = imgradient(I,'central');

gmag = I .* uint8(I_filter);

imshow(gmag,[])
title('Gradient Magnitude')



L = watershed(gmag);
Lrgb = label2rgb(L);
imshow(Lrgb)
title('Watershed Transform of Gradient Magnitude')

se = strel('disk',20);
Io = imopen(I,se);
imshow(Io)
title('Opening')

Ie = imerode(I,se);
Iobr = imreconstruct(Ie,I);
imshow(Iobr)
title('Opening-by-Reconstruction')

Ioc = imclose(Io,se);
imshow(Ioc)
title('Opening-Closing')

Iobrd = imdilate(Iobr,se);
Iobrcbr = imreconstruct(imcomplement(Iobrd),imcomplement(Iobr));
Iobrcbr = imcomplement(Iobrcbr);
imshow(Iobrcbr)
title('Opening-Closing by Reconstruction')


fgm = imregionalmax(Iobrcbr);
imshow(fgm)
title('Regional Maxima of Opening-Closing by Reconstruction')

I2 = labeloverlay(I,fgm);
imshow(I2)
title('Regional Maxima Superimposed on Original Image')

se2 = strel(ones(5,5));
fgm2 = imclose(fgm,se2);
fgm3 = imerode(fgm2,se2);

fgm4 = bwareaopen(fgm3,20);
I3 = labeloverlay(I,fgm4);
imshow(I3)
title('Modified Regional Maxima Superimposed on Original Image')

bw = imbinarize(Iobrcbr);
imshow(bw)
title('Thresholded Opening-Closing by Reconstruction')

D = bwdist(bw);
DL = watershed(D);
bgm = DL == 0;
imshow(bgm)
title('Watershed Ridge Lines)')

gmag2 = imimposemin(gmag, bgm | fgm4);
L = watershed(gmag2);

labels = imdilate(L==0,ones(3,3)) + 2*bgm + 3*fgm4;
I4 = labeloverlay(rescale(I),labels);

%imshow(I4 .* uint8(labels <= 0))
imshow(I4)

title('Markers and Object Boundaries Superimposed on Original Image')

Lrgb = label2rgb(L,'jet','w','shuffle');
imshow(Lrgb)
title('Colored Watershed Label Matrix')
%%
pks=FastPeakFind(I, ...
    max(max(I)) * 0.60, ...
    fspecial('gaussian', [100 100], 5));
xs = pks(1:2:end);
ys = pks(2:2:end);

imshow(rescale(I));
hold on;
plot(xs,ys, 'r+', 'MarkerSize', 30, 'LineWidth', 2);

total_array = zeros(1080,1920);

for i = 1:size(xs,1)
    total_array = total_array + ismember(L,L(ys(i),xs(i)));
end
figure;
%depth2 = I - min(min(I));
total_array = uint8(total_array);
imshow(depth2.*uint8(total_array <= 0));

%%
mesh(depth.*filt);


%% REST

%%
output_path = '/home/mr/Documents/hologram_output/';
output_extension = 'stl';

D = dir;
for k = 3:length(D)
    currD = D(k).name;
    cd(currD);

    reconstruct_current_folder(strcat(output_path,D(k).name,'.',output_extension),2:5:59);

    cd('..');
end
%%
output_path = '/home/mr/Documents/hologram_output/';
output_extension = 'mat';

D = dir;
for k = 3:length(D)
    currD = D(k).name;
    cd(currD);

    reconstruct_subfolders(output_path,output_extension,1:2:99);

    cd('..');
end

%%
video_reader = VideoReader('Movie-33u.avi');
frame_count = video_reader.Duration * video_reader.FrameRate;

frames = zeros(1216,1920,21);
output_frames = zeros(1216,1920,100);
line_values = zeros(frame_count,1920-700+1);

j = 1;
k = 1;

for i = 1:frame_count
    frame = readFrame(video_reader);
    frames(:,:,k) = frame(:,:,1);
    k = k + 1;
    if mod(i,21) == 0
        depth = analyze_machzehnder(double(frames),1,6.71,1.633);
        output_frames(:,:,j) = depth;
        j = j + 1;
        k = 1;
        disp('done');
    end
    %frame = readFrame(video_reader);
    %line_values(i,:) = frame(580,700:1920);
    
    
    
    %frames(:,:,i) = rgb2gray(frame);
end
%%
frames = parse_framestream('.','',1:2:99,'','tiff');
depth1 = analyze_machzehnder(double(frames),2,6.71,1.633);

for i = 1:size(frames,3)
    frames(:,:,i) = imadjust(imtophat(frames(:,:,i),strel('disk',15)));    
end

depth2 = analyze_machzehnder(double(frames),2,6.71,1.633);

mesh(depth1);
figure;
mesh(depth2);

%%
pause on

for i = 1:28
    mesh(output_frames(:,:,i));
    view([0 0 10])
    pause(0.1);
end
%%
pause on
w = gausswin(10);

filtered_line_values = zeros(frame_count,1920-700+1);

for i = 1:frame_count
    %plot(filter(w,10,line_values(i,:)));
    %pause(0.01)
    
    filtered_line_values(i,:) = filter(w,10,line_values(i,:));
end
%%
w = gausswin(10);
filtered_peaks = filter(w,10,filtered_line_values(:,100));

%%
video_reader = VideoReader('Movie-33u.avi');

output_frames = zeros(1216,1920,size(loc,1)-1);

for i = 1:size(loc,1)-1
    frames_size = loc(i+1) - loc(i);
    frames = zeros(1216,1920,frames_size);
    
    for k = 1:frames_size
        frame = readFrame(video_reader);
        frames(:,:,k) = frame(:,:,1);
    end
    
    depth = analyze_machzehnder(double(frames),1,6.71,1.633);
    output_frames(:,:,i) = depth;
    
    disp(i);
end

%%
writerObj = VideoWriter('myVideo.avi');
open(writerObj);
for i = 1:28
    mesh(output_frames(:,:,i));
    view([2 2 10]);
    output_frame = getframe(gcf);
    writeVideo(writerObj, output_frame);
end
close(writerObj);
%%
frames = parse_framestream('.','',1:2:99,'','tiff');
I = analyze_machzehnder(double(frames),2,6.71,1.633);
mesh(I);
%%
X1 = 600;
X2 = 730;
Y1 = 950;
Y2 = 1150;
output_depth = maskedImage2(X1:X2,Y1:Y2)-BW1(X1:X2,Y1:Y2)*0.2;
output_depth = imgaussfilt(output_depth .* (output_depth > 0),1);
mesh(output_depth .* (output_depth > 0));
%%
surf2stl('/home/mr/Documents/hologram_output/Exp4_Sample2_4.stl',step_x,step_x,output_depth);