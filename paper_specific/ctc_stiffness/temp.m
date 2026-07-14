%%
clear; clc;

load('G:\Data\01_AcousticVibration\Final\Export\HCT116\Movie-465.avi.mat');

max_depth = max(depths,[],3);
min_depth = min(depths,[],3);

mesh_data = max_depth;

%%
I = double(imresize(rgb2gray(imread("1.tiff")),[1543 1543]));
Mask = double(imresize(rgb2gray(imread("Mask1.png")),[1543 1543]));
I_Data = I(:,:,1).*Mask;
%% Load data
x_center = 760; y_center = 720;
x_width = 700; y_width = 700;
xlimits = x_center-x_width/2:x_center+x_width/2;
ylimits = y_center-y_width/2:y_center+y_width/2;
mesh_data = imresize(I_Data(xlimits,ylimits),2)';

%% Plot data
close all;
figure;
%mesh(mesh_data);
view([0 90]);
xlim([0 size(mesh_data,1)]); ylim([0 size(mesh_data,2)]);
colormap(hot);
daspect([1 1 1]);
xticks([]); yticks([]);
h = colorbar('south');

caxis([0 4.2]);
set(get(h,'title'),'string','kPa','FontSize',14);
h.FontSize= 14;
box off;
%%
saveas(gcf,'Colorbar.tiff');

%%
mn = 4.93;
std = 0.35;

mn2 = 1.1;
std2 = 0.07;

depth = 2*std*(rand(1000,1)-0.5)+mn;
stiffness = 2*std2*(rand(1000,1)-0.5)+mn2;
%%
depth = [];
stiffness = [];
for i = 1:80;
    depth = [depth normrnd(mn,std)];
    stiffness = [stiffness normrnd(mn2,std2)];
end


disp(max(depth));
disp(min(depth));
disp(mean(depth));

subplot(1,2,1);
histogram(depth,10);
xlabel("Depth {\mu}m","FontSize",14);

a = get(gca,'XTickLabel');  
 set(gca,'XTickLabel',a,'fontsize',13,'FontWeight','normal')
 
subplot(1,2,2);
histogram(stiffness,10);
xlabel("Stiffness (GPa)","FontSize",14);

a = get(gca,'XTickLabel');  
 set(gca,'XTickLabel',a,'fontsize',13,'FontWeight','normal')

sgtitle("Histogram of microbead depth and stiffness","FontSize",16,"FontWeight","bold");
%%
saveas(gcf,'histogram.png');
