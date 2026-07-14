clear;clc;close all;

input_file_path = 'D:/RV/Projects/116E743/Data/AcousticFlow/2.mp4'; 

%% 
vr = VideoReader(input_file_path);

frames = RVL.FrameParser.ParseFramesFromVideoReader(vr,1:100:1001);

for i = 1:size(frames,2)
    I = frames(50:end-50,50:end-50,i);

    [U,V] = RVL.GradientVectorFlow.Calculate(I); 
    
    Idiv = divergence(U,V);

    Iseg = rescale(Idiv);
    Ibw = imbinarize(Iseg, 'adaptive');
    
    imshowpair(Iseg,Ibw,'montage');
    
    pause(1);
end

%%

I = gaussianBlur(I,s);

[U,V] = RVL.GVF(I,alpha,mu,iter);
    
%%

for i = 1:100:1000
    disp(i);
    vr.CurrentTime = i / vr.FrameRate;
    I0 = readFrame(vr);
    I0 = I0(:,:,1);
    I=double(I0(70:end-250,50:end-50,1));
    I = gaussianBlur(I,s);

    [u,v] = GVF(I, alpha, mu, iter);

    dv = divergence(u,v);

    Iseg = rescale(-dv);
    %imshow(Iseg);
    writeVideo(vw,Iseg);
end

close(vw);
%%
vr = VideoReader('gvf_output2.avi');
v_len = vr.Duration * vr.FrameRate;

figure;

for i = 1:v_len
    disp(i);
    I = readFrame(vr);
    
    
    subplot(2,1,2);
    hs = imhist(I);
    plot(hs);
    
    [m,ind] = max(hs);
    
    if ind >= 127
       I = 256-I;
    end
    
    subplot(2,1,1);
    imshow(rescale(I));
    
    pause(0.1);
end
%%
clear; clc; 
vr = RVL.VideoReaderRV('1.mp4',1:100:1001);
vr.SetROI(60,60,60,60);

for i = 1:5
    I = vr.QueryFrame();
    vr.CurrentIndex
    
    imshow(I);
    pause(1);
end
%%
mask = zeros(size(Ibw));
mask(25:end-25,25:end-25) = 1;
for i = 600:10:600
bw = activecontour(Ibw,mask,i);
imshow(bw);
pause(0.1);
end

%%
input_frames = read_multiple_frames('../Data/1.mp4',1:10:201);
input_frames = input_frames(100:size(input_frames,1),1:size(input_frames,2),:);

vw = VideoWriter('../Data/output');
open(vw);

opticFlow = opticalFlowFarneback;

h = figure;
movegui(h);
hViewPanel = uipanel(h,'Position',[0 0 1 1],'Title','Plot of Optical Flow Vectors');
hPlot = axes(hViewPanel);

for i = 1:size(input_frames,3)
    flow = estimateFlow(opticFlow,input_frames(:,:,i));
    imshow(input_frames(:,:,i))
    hold on
    plot(flow,'DecimationFactor',[15 15],'ScaleFactor',600,'Parent',hPlot);
    hold off
    
    F = getframe(gcf);
    [X, Map] = frame2im(F);
    
    writeVideo(vw,X);
end

close(vw);