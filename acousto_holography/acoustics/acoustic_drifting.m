clear;
clc;

rgb = imread('hct.png');
I = rgb2gray(rgb);
subplot(3,2,1);
imshow(I);

gmag = imgradient(I,'intermediate');
%gmag = imgaussfilt(gmag,2);
gmag = gmag.*imbinarize(gmag,5);
subplot(3,2,1);
%imshow(gmag,[])
%title('Gradient Magnitude')

L = watershed(gmag);
Lrgb = label2rgb(L);
subplot(3,2,2);
imshow(Lrgb)
title('Watershed Transform of Gradient Magnitude')

se = strel('disk',5);
Io = imopen(I,se);
%imshow(Io)
%title('Opening')

se2 = strel('disk',5);
Ie = imerode(I,se2);
Iobr = imreconstruct(Ie,I);
subplot(3,2,3);
imshow(Iobr)
title('Opening-by-Reconstruction')

%Ioc = imclose(Io,se);
%imshow(Ioc)
%title('Opening-Closing')

Iobrd = imdilate(Iobr,se);
Iobrcbr = imreconstruct(imcomplement(Iobrd),imcomplement(Iobr));
Iobrcbr = imcomplement(Iobrcbr);
%imshow(Iobrcbr)
%title('Opening-Closing by Reconstruction')

fgm = imregionalmax(Iobrcbr);
%imshow(fgm)
%title('Regional Maxima of Opening-Closing by Reconstruction')

I2 = labeloverlay(I,fgm);
%imshow(I2)
%title('Regional Maxima Superimposed on Original Image')

se2 = strel(ones(5,5));
fgm2 = imclose(fgm,se2);
fgm3 = imerode(fgm2,se2);

fgm4 = bwareaopen(fgm3,100);
fgm4 = bwareaopen(fgm3,20)-fgm4;
I3 = labeloverlay(I,fgm4);
subplot(3,2,4);
imshow(I3-150)
title('Modified Regional Maxima Superimposed on Original Image')

bw = imbinarize(Iobrcbr);
%imshow(bw)
%title('Thresholded Opening-Closing by Reconstruction')

D = bwdist(bw);
DL = watershed(D);
bgm = DL == 0;
imshow(bgm)

gmag2 = imimposemin(gmag, bgm | fgm4);
L = watershed(gmag2);
%%
L_max = max(max(L));
threshold = 10000;

for i = 1:L_max
    L_count = size(L(L==i),1);
    if L_count > threshold
        L(L==i) = 0;
    end
end
%%
labels = imdilate(L==0,ones(3,3)) + 3*bgm + 3*fgm4;
I4 = labeloverlay(I,labels);
subplot(3,2,5);
imshow(I4)
title('Markers and Object Boundaries Superimposed on Original Image')

Lrgb = label2rgb(L,'jet','w','shuffle');
imshow(Lrgb)
title('Colored Watershed Label Matrix')

subplot(3,2,6);
imshow(I)
hold on
himage = imshow(Lrgb);
himage.AlphaData = 0.3;
title('Colored Labels Superimposed Transparently on Original Image')
%%
clear clc;
close all;

tic;
step_count = 1200;

mu = zeros(4,step_count);
sigma = zeros(4,step_count);

titles = ["HUVEC Trajectories", ...
    "HCT-116 Trajectories", ...
    "MOLT-4 Trajectories", ...
    "Lymphocyte Trajectories"];

mu(1,:) = linspace(-0.0001,0.0001,step_count);
mu(2,:) = [linspace(-0.0001,0.0001,step_count/2) linspace(0.0001,-0.0001,step_count/2)];
mu(3,:) = sin(linspace(-0.00015,0.00015,step_count));
mu(4,:) = sin(linspace(-0.00015,0.00015,step_count));

sigma(1,:) = 0.012;
sigma(2,:) = 0.014;
sigma(3,:) = 0.018;
sigma(4,:) = 0.020;

colors = [.6 .4 .4; .6 .6 .4; .4 .6 .4; .4 .6 .6];

cell_count = 100;
mean_vels = zeros(4,cell_count);
mean_accs = zeros(4,cell_count);

for m = 1:4
for j = 1:cell_count
    dx = 0;
    dy = 0;

    x = [normrnd(0,200)];
    y = [normrnd(0,200)];
    z = [0:0.1:(step_count-1)*0.1];

    for i = 1:step_count-1
        s1 = normrnd(mu(m,i), sigma(m,i));
        dx = dx + 1 * (s1);
        s2 = normrnd(mu(m,i), sigma(m,i));
        dy = dy + 1 * (s2);


        x = [x x(size(x,2))+dx];
        y = [y y(size(y,2))+dy];
    end
    crt = 0.0003;
    color_vector = [colors(m,1)+crt*j colors(m,2)+crt*j colors(m,3)+crt*j];
    subplot(4,1,m);
    plot3(z,x,y,'LineWidth',1.2,'Color',color_vector);
    title(titles(m));
    
    % Mean velocity
    dfx = mean(diff(x));
    dfy = mean(diff(y));
    mean_velocity = sqrt(dfx*dfx+dfy*dfy);
    mean_vels(m,j) = mean_velocity;

    % Mean acceleration
    ddfx = mean(diff(diff(x)));
    ddfy = mean(diff(diff(y)));
    mean_acc = sqrt(ddfx*ddfx+ddfy*ddfy);
    mean_accs(m,j) = mean_acc;
    
    hold on;
end

daspect([0.05 1 1])
zlim([-120 120]);
ylim([-120 120])
grid on;
view([5 25])
end
toc;
%%
subtitles = ["HUVEC","HCT-116","MOLT-4","Lymphocyte"];
figure('Position',[10 10 1000 250]);
for i = 1:4
    %subplot(1,4,i); 
    %A = mean_accs(i,:)*1000;
%hist(A,20);
    subplot(1,4,i); hist(mean_vels(i,:),20);
    xlabel(subtitles(i));
    end

    sgtitle('Histogram of Mean Velocities');
% 

%%
x = randn(100,20);
param_titles = ["HUVEC Parameters","HCT-116 Parameters","MOLT-4 Parameters","Lymphocyte Parameters"];

for i = 1:4
subplot(5,4,16+i)
boxplot(x(:,(i-1)*5+1:(i-1)*5+5),'PlotStyle','compact');
title(param_titles(i));
ylim([-5,5]);
end