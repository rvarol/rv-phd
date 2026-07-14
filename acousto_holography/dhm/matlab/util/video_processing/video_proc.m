v = VideoReader('Movie-286-Movie Export-01.avi');

IntensityVector = FrameParser.GetIntensityVectorFromVideoReader(v, ...
                      [100,100], ...
                      1:v.Duration*v.FrameRate-1);

plot(IntensityVector);
%%
InitialFrame = 162;
SamplingPeriod = 4;
FinalFrame = 369;

Frames = FrameParser.ParseFramesFromVideoReader(v,InitialFrame:SamplingPeriod:FinalFrame);
%%
FrameCount = 20;
FrameOffset = 20;
for i = InitialFrame:FrameOffset:InitialFrame+FrameOffset*FrameCount
    FinalFrame = i + 50 * SamplingPeriod;
    Frames = FrameParser.ParseFramesFromVideoReader(v,i:SamplingPeriod:FinalFrame);
    Depth = Reconstructor.Reconstruct(double(Frames(:,:,1:1+i)),1);
end
%%
for i = 20:20
Depth = Reconstructor.Reconstruct(double(Frames(:,:,1:1+i)),1);
mesh(-Depth);
view([-63.959999999999994,70.966457680250784]);
pause(1);
end
%%
FrameCount = 10;
%DepthVector = zeros(1,FrameCount);
DepthVector = [];

figure('units','normalized','outerposition',[0 0 1 1]);

v = VideoWriter('output.mp4');
open(v);

for i = 1:FrameCount
    Depth = Reconstructor.Reconstruct(double(Frames(:,:,i:i+22)),2);
    FilteredDepth = Depth;
    DepthVector(i) = FilteredDepth(132,108);
    
    clf;
    
    subplot(1,2,1);
    
    plot(DepthVector,'color','red');
    hold on; 
    plot(i,FilteredDepth(132,108),'or','color','blue','LineWidth',2,'MarkerFaceColor','blue');
    
    title({"Hücre üzerinde seçilen bir noktadan","ölçülen yer de?i?tirme miktar?"},'FontSize',18);
    xlim([0 FrameCount]);
    ylim([0 10]);
    xlabel('Frame','FontSize',15)
    ylabel('Yer de?i?tirme (um)','FontSize',15)
    
    subplot(1,2,2);
    mesh(FilteredDepth);
    xlim([0 256]);
    ax = gca;
    ax.FontSize = 13; 
    xlabel('X Axis (pixels)','rotation', 65,'FontSize',15)
    ylim([0 230]);
    ylabel('Y Axis (pixels)','rotation', -28,'FontSize',15)
    zlim([-12 12]);
    zlabel('Depth (um)','rotation', 90,'FontSize',15);
    title({"HCT-116 hücrelerinin 20 Hz'lik","dalgaya verdikleri titre?im cevab?"},'FontSize',18);
    
    
    view([-63.959999999999994,70.966457680250784]);
    pause(0.1);
    
    F = getframe(gcf);
    writeVideo(v,F);
end

close(v);
%%
files = dir;

for i = 3:size(files,1)
    cd(files(i).name);
    
    subfiles = dir;
    filename = subfiles(3).name;
    
    cd('..');
    
    movefile(sprintf('%s\\%s',files(i).name,filename),sprintf('%s',filename));
end
%%
files = dir;

for i = 3:size(files,1)
    movefile(files(i).name,sprintf('%d.tif',i-2));
end
%%
video_file = 'Movie-112-Movie Export-04.avi';
%%
v = VideoReader(video_file);

frame_count = v.FrameRate * v.Duration;

int_arr = zeros(frame_count,1);

for i = 1:frame_count
    frame = readFrame(v);
    
    %imshow(frame);
    
    int_arr(i) = frame(5,5);
    
   
end
%%
plot_interval = 1:frame_count;
%plot_interval = 1000:4000;

plot(int_arr(plot_interval));

%%
xout = medfilt1(int_arr,50);
plot(int_arr(plot_interval));
hold on;
plot(xout(plot_interval),'LineWidth',3);
%%
[pks,locs] = findpeaks(xout,'MinPeakDistance',1,'MinPeakProminence',15);

phase_locs = zeros(size(locs,1),1);

phase_locs(1) = floor(locs(1) / 2);

for i = 1:size(locs,1)-1
    phase_locs(i+1) = floor((locs(i)+locs(i+1))/2);
end

%%
v = VideoReader(video_file);

start_index = 1;
step = 1;
step_count = 100;

frame_width = 280;
frame_height = 192;

depth_frame_count = 15;

depths = zeros(frame_width,frame_height,depth_frame_count);

for k = 1:1:depth_frame_count
    current_start_index = start_index + step*k*step_count
    
    frame_index = 1;
    frames = zeros(frame_width,frame_height,step_count);
    
    for i = current_start_index:step:current_start_index+step*step_count
        v.CurrentTime = i/v.FrameRate;

        frame = readFrame(v);

        frames(:,:,frame_index) = rgb2gray(frame);
        frame_index = frame_index + 1;
    end
    
    depth = analyze_machzehnder(double(frames),1,4.73,1.633);
    depths(:,:,k) = depth;
end
%%
pause on;

for i = 1:depth_frame_count
    I = depths(:,:,i);
    I(I == 0) = -100;
    mesh(I);
    view([25 25]);
    zlim([-20,50]);
    pause(0.1);
end
%%
pause on;
for i = 1:depth_frame_count-2
    mesh(depths1(:,:,i)); view([80 75]);
    subplot(2,2,2); mesh(depths2(:,:,i)); view([80 75]);
    subplot(2,2,3); mesh(depths3(:,:,i)); view([80 75]);
    subplot(2,2,4); mesh(depths4(:,:,i)); view([80 75]);
    %view([80 75]);
    zlim([-20,50]);
    pause(0.1);
end
%%
pause on;

figure;

for i = 1:size(frames,3)
    imshow(uint8(frames(:,:,i)))
    
    pause(0.5)
end
%%

for init_loc = 4000:100:4100
frames = zeros(512,1024,15);

for i = 0:49
    current_loc = init_loc + 25*i;
    
    v.CurrentTime = (current_loc-1)/v.FrameRate;
    
    frame = readFrame(v);
    
    frames(:,:,i+1) = rgb2gray(frame);
end

depth = analyze_machzehnder(double(frames),1,4.73,1.633);
mesh(-depth);
pause
end
%%
frames = parse_framestream('.','',1:1:99,'','tiff');
depth = analyze_machzehnder(double(frames),4,4.73,1.633); 
mesh(depth);
%%
new_filtered = zeros(size(frames));
for i = 10:30
    disp(i);
%y = im2double(imread('Cameraman256.png')); 
randn('seed', 0);
y = double(frames(:,:,i));
sigma = 25;
%z = y + (sigma/255)*randn(size(y));
[NA, y_est] = BM3D(1, y, sigma); 
PSNR = 10*log10(1/mean((y(:)-y_est(:)).^2));
new_filtered(:,:,i) = y_est;
end
%%
depth = analyze_machzehnder(double(new_filtered(:,:,1:30)),1.7,4.73,1.633); 
mesh(depth);
%%

frames1 = parse_framestream('.','',1:5:249,'','tiff');
frames2 = parse_framestream('.','',2:5:249,'','tiff');
frames3 = parse_framestream('.','',3:5:249,'','tiff');
frames4 = parse_framestream('.','',4:5:249,'','tiff');
frames5 = parse_framestream('.','',5:5:249,'','tiff');
depth1 = analyze_machzehnder(double(frames1),2,4.73,1.633); 
depth2 = analyze_machzehnder(double(frames2),2,4.73,1.633); 
depth3 = analyze_machzehnder(double(frames3),2,4.73,1.633); 
depth4 = analyze_machzehnder(double(frames4),2,4.73,1.633); 
depth5 = analyze_machzehnder(double(frames5),2,4.73,1.633); 

depth6 = (depth1 + depth2 + depth3 + depth4 + depth5) / 5;

%%
figure;
subplot(1,2,1); imshow(rescale(y));
subplot(1,2,2); imshow(y_est);