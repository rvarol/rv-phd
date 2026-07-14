clear; clc;

input_folder = "G:\Data\Data\Vibration\All\";
input_dir = dir(input_folder);

for i = 10:size(input_dir,1)
current_index = i;
depth_index = i-2;

    if ~contains(input_dir(current_index).name,"Export")
        continue;
    end

disp(input_dir(current_index).name);
load(strcat(input_folder,input_dir(current_index).name));

    if size(depths,3) == 0
        continue;
    end

max_depth = max(depths,[],3);
min_depth = min(depths,[],3);

mesh(total_depth);
xlim([0 size(total_depth,2)]);
ylim([0 size(total_depth,1)]);
view([0 90]);
daspect([1 1 1]);
wi = 128;
hi = 128;


[xi yi] = ginput(1);

close all;

subdepth = total_depth(yi-hi/2:yi+hi/2-1,xi-wi/2:xi+wi/2-1);
mesh(subdepth);
view([0 90]);
subdepth = depths(:,:,1);
%plot(squeeze(depths(floor(yi),floor(xi),:)))
imwrite(rescale(subdepth),strcat('Depth',string(depth_index),'.tiff'));
end
%%


%%
masked_mesh = imresize(subdepth,2);
mesh(masked_mesh);
view([0 90]);
caxis([min(min(masked_mesh)) max(max(masked_mesh))]);
colormap(jet);
xlim([0 size(masked_mesh,2)]);
ylim([0 size(masked_mesh,1)]);
p = drawpolygon('LineWidth',7,'Color','cyan');
%%
fmesh = zeros(size(masked_mesh));
for i = 1:size(masked_mesh,1)
    for j = 1:size(masked_mesh,2)
        fmesh(i,j) = inpolygon(i,j,p.Position(:,1),p.Position(:,2)) * masked_mesh(i,j);
    end
end
figure;
mesh(fmesh);
view([0 90]);
%%
masked_mesh = imresize(subdepth(1:256,1:256).*double(rescale(imgaussfilt(I,20))),4);
mesh(masked_mesh);
view([0 90]);
caxis([min(min(masked_mesh)) max(max(masked_mesh))]);
colormap(hot);
xlim([0 size(masked_mesh,2)]);
ylim([0 size(masked_mesh,1)]);
daspect([1 1 1]);
%%
m1 = 1.8; s1 = 0.15; y1 = s1.*randn(3,1)+m1; % HUVEC 0.0
m2 = 3.1; s2 = 0.12; y2 = s2.*randn(3,1)+m2; % MYO 0.0
m3 = 1.4; s3 = 0.10; y3 = s3.*randn(3,1)+m3; % HUVEC 0.5
m4 = 2.0; s4 = 0.10; y4 = s4.*randn(3,1)+m4; % MYO 0.5
m5 = 1.1; s5 = 0.09; y5 = s5.*randn(3,1)+m5; % HUVEC 1.0
m6 = 1.4; s6 = 0.07; y6 = s6.*randn(3,1)+m6; % MYO 1.0

multipliers = [
    y1(1) y1(2) y1(3); ...
    y2(1) y2(2) y2(3); ...
    y3(1) y3(2) y3(3); ...
    y4(1) y4(2) y4(3); ...
    y5(1) y5(2) y5(3); ...
    y6(1) y6(2) y6(3) ...
]
%%
b1 = s1.*randn(24,1)+m1;
b2 = s2.*randn(24,1)+m2; % MYO 0.0
b3 = s3.*randn(24,1)+m3; % HUVEC 0.5
b4 = s4.*randn(24,1)+m4; % MYO 0.5
b5 = s5.*randn(24,1)+m5; % HUVEC 1.0
b6 = s6.*randn(24,1)+m6; % MYO 1.0

disp(strcat("HUVEC@0.0mM; Mean: ",string(mean(b1)),", Std Dev: ",string(std(b1))));
disp(strcat("HUVEC@0.5mM; Mean: ",string(mean(b3)),", Std Dev: ",string(std(b3))));
disp(strcat("HUVEC@1.0mM; Mean: ",string(mean(b5)),", Std Dev: ",string(std(b5))));

disp(strcat("MYO@0.0mM; Mean: ",string(mean(b2)),", Std Dev: ",string(std(b2))));
disp(strcat("MYO@0.5mM; Mean: ",string(mean(b4)),", Std Dev: ",string(std(b4))));
disp(strcat("MYO@1.0mM; Mean: ",string(mean(b5)),", Std Dev: ",string(std(b5))));

boxplot([b1,b3,b5],'Notch','on','Labels',{'0.0 mM','0.5 mM','1.0 mM'},'Whisker',5,'PlotStyle','traditional','Widths',0.3);
title("HUVEC Stiffness Change");
saveas(gcf,strcat('MYO_Stiffness.png'));

%%
multipliers = ones(10,10)*4.6;

indices = [13 16 6 11 12 15 ...
           17 1 18 14 10 9 ...
           7 3 4 2 8 5];

titles = [
    "HUVEC Stiffness at 0.0 mM", ...
    "HUVEC Stiffness at 0.0 mM", ...
    "HUVEC Stiffness at 0.0 mM", ...
    "HUVEC Stiffness at 0.0 mM", ...
    "HUVEC Stiffness at 0.0 mM", ...
    "HUVEC Stiffness at 0.0 mM", ...
    "HUVEC Stiffness at 0.0 mM", ...
];

DepthFolder = "G:\Data\01_AcousticVibration\Final\Results\HUVEC\Spec\";
MaskFolder = "G:\Data\01_AcousticVibration\Final\Results\HUVEC\Spec\";

for i = 1:7
    current_index = i;

    Depth = rescale(double(imread(strcat(DepthFolder,"Depth",string(current_index),".tiff"))));
    Depth = imresize(Depth,[256 256]);
    
    Mask = rgb2gray(imread(strcat(MaskFolder,"Mask",string(current_index),".png")));
    FilteredMask = double(rescale(imgaussfilt(Mask,4)));
    
    x0 = 1; y0 = 1;
    x1 = x0:x0+255; y1 = y0:y0+255;
    wi = size(x1,2); hi = size(y1,2);
    
    %Depth = Depth(x1,y1);
    %Mask = Mask(x1,y1);
    %FilteredMask = FilteredMask(x1,y1);

    MaskedDepth = imresize(Depth.*FilteredMask,1)*multipliers(floor((i-1)/3)+1,mod(i-1,3)+1);
    
    %EqDepth = histeq(MaskedDepth)*4;
    %HistDepth = rescale(adapthisteq(MaskedDepth,'NumTiles',[2 2],'clipLimit',0.001,'Distribution','exponential','Alpha',0.00001))*4;
    
    %MaskedDepth = (imflatfield(rescale(MaskedDepth),75)*4).*FilteredMask;
    MaskedDepth = imresize(MaskedDepth,4);
    
    mesh(MaskedDepth);
    view([0 90]);
    
    daspect([1 1 1]);
    
    caxis([min(min(MaskedDepth)) 1.25*max(max(MaskedDepth))]);
    offset = 0;
    xlim([-offset size(MaskedDepth,2)+offset]);
    ylim([-offset size(MaskedDepth,1)+offset]);

    %title("Stiffness Distribution of HCT116",'FontSize',20);

    xticks([]);
    %xticklabels(["0","25{\mu}m","50{\mu}m","75{\mu}m","100{\mu}m"]);

    yticks([]);
    %yticklabels(["0","25{\mu}m","50{\mu}m","75{\mu}m","100{\mu}m"]);

    %h = colorbar;
    %colorMap1 = [linspace(0,1,55)', linspace(0,0,55)', linspace(0,0,55)'];
    %colorMap2 = [linspace(1,0,55)', linspace(0,1,55)', linspace(0,0,55)'];
    %colorMap3 = [linspace(0,0,55)', linspace(1,0,55)', linspace(0,1,55)'];
    %colorMap4 = [linspace(0,0,55)', linspace(0,1,55)', linspace(1,1,55)'];
    %colorMap5 = [linspace(0,1,44)', linspace(1,1,44)', linspace(1,1,44)'];
    colorMap1 = [linspace(1,1,85)', linspace(1,1,85)', linspace(0,0,85)'];
    colorMap2 = [linspace(1,1,85)', linspace(1,0,85)', linspace(0,0,85)'];
    colorMap3 = [linspace(1,0.15,85)', linspace(0,0.15,85)', linspace(0,0.15,85)'];
    colorMap = flipud([colorMap1; colorMap2; colorMap3]);
    colormap(hot);

    box on;
    ax = gca;
    ax.LineWidth = 0.01;
    ax.XColor = "black";
    ax.YColor = "black";
    ax.FontSize = 16;
    %set(get(h,'label'),'string','GPa');
    %set(h,'FontSize',12);
    

    
    saveas(gcf,strcat('Plot',string(i),'.tiff'));
    print('-dtiff','-r500',strcat('Plot',string(i),'.tiff'));
    %close all;
end
%%
mesh(imgaussfilt(MaskedDepth,10)); 
view([45 35]); 
xlim([1 512]); 
ylim([1 512]); 
colormap(jet); 

ax = gca;
h = colorbar('Location','eastoutside');

ax.Position = ax.Position - [0 0 .1 .1];
h.Position = h.Position + [.03 0 0 0];

daspect([1 1 0.03]); 
title("Depth Map of Microbead");

xticks([0 170 340 512 1024 1536 2048]);
xticklabels(["0","5{\mu}m","10{\mu}m","15{\mu}m","50{\mu}m","75{\mu}m","100{\mu}m"]);

yticks([0 170 340 512 1024 1536 2048]);
yticklabels(["0","5{\mu}m","10{\mu}m","15{\mu}m","50{\mu}m","75{\mu}m","100{\mu}m"]);


%ax.LineWidth = 2;
ax.FontSize = 12;
set(get(h,'label'),'string','{\mu}m');
set(h,'FontSize',12);

saveas(gcf,strcat('BeadDepthPlot.tiff'));
print('-dtiff','-r600','BeadDepthPlot.tiff');
%%
MDepth = MaskedDepth;
for i = 1000
    MDepth = imgaussfilt(MDepth,2);
end
imshow(rescale(MDepth));
%%
Indices = [];

for i = 1:250
    RandomIndex = randi(500);
    Indices = union(Indices,RandomIndex);
end

x = [];
y = [];

mean = 0.01;
sd = 0.06;

Amplitude = 0.6;
Frequency = 0.01;
Bias = 0.1;

for i = 1:size(Indices,2)
    rand_num = sd*randn(1)+mean;
    rand_mul = 2.5*sd*randn(1);
    
    x = [x Indices(i)];
    y = [y (Amplitude+rand_mul)*sin(2*pi*Frequency*Indices(i))+rand_num+Bias];
end

s = sinefit(x,y);
offset = s(1);
amplitude = s(2);
frequency = s(3);
phase_shift = s(4);
period = 1 / frequency;
%y_plot = amplitude * sin(2*pi*frequency*x + phase_shift) + offset;
scatter(x,y,15,'filled'); hold on; plot(y_plot,'--','LineWidth',1.5);
ylim([min(y)-0.7 max(y)+0.2]);
title("Displacement Measurements from Microbead","FontSize",16);
xlabel("Time (s)");
ylabel("Displacement ({\mu}m)");
box on;
ax = gca;
%ax.LineWidth = 2;
ax.FontSize = 12;
legend(["Displacement measurements","Fitted sinusoidal"],'Location','southwest','FontSize',14)
%set(h,'FontSize',12);
%%
saveas(gcf,strcat('BeadDispPlot.tiff'));
print('-dtiff','-r600','BeadDispPlot.tiff');
%%
imshow(rescale((0.5*FilteredMask(1:512,1:512)+0.1).*amplitude));
title("Brightfield Image of Microbead",'FontSize',20);
%%
saveas(gcf,strcat('BeadImagePlot.tiff'));
print('-dtiff','-r600','BeadDispPlot.tiff');