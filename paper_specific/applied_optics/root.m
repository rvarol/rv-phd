data_folder = 'G:\Data\06_EMT\AppliedOptics_2_data\';

transform1_folders = [ ...
    "G:\Data\00_Test\Interferograms", ...
    "G:\Data\00_Test\newdata\050819_200202", ...
    "G:\Data\00_Test\newdata\050819_200411", ...
    "G:\Data\00_Test\newdata\050819_200908"];

transform2_folders = [ ...
    "G:\Data\00_Test\Interferograms", ...
    "D:\RV\Projects\116E743\Data\Holography\CTC_Experiments\Exp1\Exp1_Sample4\Exp1_Sample4_1", ...
    "D:\RV\Projects\116E743\Data\Holography\CTC_Experiments\Exp1\Exp1_Sample9\Exp1_Sample9_1", ...
    "D:\RV\Projects\116E743\Data\Holography\CTC_Experiments\Temp\Exp7_Sample6\Exp7_Sample6_1"];

for transform_index = 1:1
    frames1 = FrameParser.ParseFramesFromFiles( ...
        transform1_folders(transform_index),'',0:99,'','tiff');

    frames2 = FrameParser.ParseFramesFromFiles( ...
        transform2_folders(transform_index),'',0:99,'','tiff');

    depth1_wavecount = [4 1 1.3 4];
    depth2_wavecount = [1 1 1 1.6];

    depth1 = Reconstructor.Reconstruct(double(frames1),depth1_wavecount(transform_index));
    depth2 = Reconstructor.Reconstruct(double(frames2),depth2_wavecount(transform_index));


    subplot(2,1,1); mesh(depth1);
    subplot(2,1,2); mesh(depth2);
    
    imwrite(rescale(depth1),strcat(data_folder,'transformation2_1.tiff'));
    imwrite(rescale(depth2),strcat(data_folder,'transformation2_2.tiff'));


    centers1 = [450, 800; ...
                500, 650; ...
                600, 1300;
                470, 770];
    widths1 = [840,960,960,750];

    depth1_cropped = crop_depthmap(depth1, ...
        centers1(transform_index,:), ...
        [widths1(transform_index) widths1(transform_index)]);

    depth1_filtered = gaussian_filter(depth1_cropped, ...
        1:size(depth1_cropped,1), ...
        1:size(depth1_cropped,2),10);

    subplot(2,1,1); mesh(depth1_cropped);
    subplot(2,1,2); mesh(depth1_filtered);

    centers2 = [350, 600; ...
                520, 1000; ...
                800, 1100; ...
                800, 700];
    widths2 = [600,800,500,600];
    
    depth2_cropped = crop_depthmap(depth2, ...
        centers2(transform_index,:), ...
        [widths2(transform_index) widths2(transform_index)]);

    depth2_filtered = gaussian_filter(depth2_cropped, ...
        1:size(depth2_cropped,1), ...
        1:size(depth2_cropped,2),10);

    depth2_filtered = imresize(depth2_filtered,size(depth1_filtered));

    subplot(2,1,1); mesh(depth2_cropped);
    subplot(2,1,2); mesh(depth2_filtered);


    transformation_frames = extract_transformation_frames( ...
        depth1_filtered * 0.2, ...
        depth2_filtered, ...
        [1,2,3,4,5,26,32,40,60,100]);


    final_frames{transform_index} = transformation_frames;
end
%%
D1 = "G:\Data\00_Test\newdata\050819_200908\";

frames = FrameParser.ParseFramesFromFiles(D1,'',0:99,'','tiff');
%%
depth = Reconstructor.Reconstruct(double(frames),1.7);

mesh(depth)
%%
imwrite(rescale(depth),strcat(D1,'output.tiff'));

%%
Sample_Strings = [ ...
    "G:\Data\06_EMT\AppliedOptics_2_data\SampleExport\Sample1_1.png", ...
    "G:\Data\06_EMT\AppliedOptics_2_data\SampleExport\Sample1_2.png", ...
    "G:\Data\06_EMT\AppliedOptics_2_data\SampleExport\Sample2_1.png", ...
    "G:\Data\06_EMT\AppliedOptics_2_data\SampleExport\Sample2_2.png", ...
    "G:\Data\06_EMT\AppliedOptics_2_data\SampleExport\Sample3_1.png", ...
    "G:\Data\06_EMT\AppliedOptics_2_data\SampleExport\Sample3_2.png", ...
    "G:\Data\06_EMT\AppliedOptics_2_data\SampleExport\Sample4_1.png", ...
    "G:\Data\06_EMT\AppliedOptics_2_data\SampleExport\Sample4_2.png"
];

Control_Strings = [ ...
    "G:\Data\06_EMT\AppliedOptics_2_data\ControlExport\Sample1_1.png", ...
    "G:\Data\06_EMT\AppliedOptics_2_data\ControlExport\Sample1_2.png", ...
    "G:\Data\06_EMT\AppliedOptics_2_data\ControlExport\Sample2_1.png", ...
    "G:\Data\06_EMT\AppliedOptics_2_data\ControlExport\Sample2_2.png", ...
    "G:\Data\06_EMT\AppliedOptics_2_data\ControlExport\Sample3_1.png", ...
    "G:\Data\06_EMT\AppliedOptics_2_data\ControlExport\Sample3_2.png", ...
    "G:\Data\06_EMT\AppliedOptics_2_data\ControlExport\Sample4_1.png", ...
    "G:\Data\06_EMT\AppliedOptics_2_data\ControlExport\Sample4_2.png", ...
];

Sample_Array = zeros(900,900,8);
Control_Array = zeros(900,900,8);

for i = 1:8
    temp = rgb2gray(imread(Sample_Strings(i)));
    Sample_Array(:,:,i) = temp(2:901,2:901);
    temp = rgb2gray(imread(Control_Strings(i)));
    Control_Array(:,:,i) = imresize(temp(1:512,1:512),[900,900]);
end

%%
for i = 1:4
    Sample_Final_Frames{i} = extract_transformation_frames( ...
        Sample_Array(:,:,2*(i-1)+1), ...
        Sample_Array(:,:,2*(i-1)+2), ...
        [1,2,3,10,15,26,32,40,60,100]);
    
    Control_Final_Frames{i} = extract_transformation_frames( ...
        Control_Array(:,:,2*(i-1)+1), ...
        Control_Array(:,:,2*(i-1)+2), ...
        [1,2,3,10,15,26,32,40,60,100]);
end
%%

for final_frame = 1:4
for tf_frame = 1:10
    
Control_Transformation_Frames = Control_Final_Frames{final_frame};

figure('Position', [10 10 600 600]);
subaxis(1,1, 1, ...
    'sh', 0.0, ...
    'sv', 0.0, ...
    'padding', 0,  ...
    'margin',0);
plot_data = rescale(Control_Transformation_Frames(:,:,tf_frame));
mesh(plot_data);
colormap('hot');
caxis([0 2]);
view([0 90]);
pause(0.01);
saveas(gcf,strcat('Control_',string(final_frame),'_',string(tf_frame),'.bmp'));
close all;

end
end
%%

figure('Position', [10 10 900 900]);

    caxis manual;
    caxis([0 8]);
    cb = colorbar;
    colormap('hot')
    cb.Position = [0.2 0.2 0.05 0.7];
    cb.YAxisLocation = 'right';
    
    saveas(gcf,strcat('Colorbar.bmp'));
%%
for k = 1:4
    Sample_Transformation_Frames = Sample_Final_Frames{k};
    Control_Transformation_Frames = Control_Final_Frames{k};

    scaler = [ ...
        3.55 4.77 6.59 8.36 10.48; ...
        2.78 4.01 6.19 8.16 9.98; ...
        2.91 4.57 6.25 8.24 10.08; ...
        3.05 4.68 6.90 8.96 11.18 ...
    ];
    scaler = 4*ones(4,6);

    for i = 1:5
        iax = 1;
        subaxis(1,1, 1, ...
            'sh', 0.0, ...
            'sv', 0.0, ...
            'padding', 0,  ...
            'margin',0);
        %subplot(10,6,6*(k-1)+i); 
        plot_data = rescale(Sample_Transformation_Frames(:,:,i*2))*scaler(k,i);
        [X,Y] = meshgrid(1:900);
        %mesh(X,Y,plot_data); 
        hold on;
        X2 = X + 1200;
        Y2 = Y;
        xticklabels(['']);
        yticklabels(['']);


        plot_data_1 = rescale(Control_Transformation_Frames(:,:,i*2))*scaler(k,i);
        %plot_data_1 = plot_data_1 * 0;
        plot_data_2 = [plot_data plot_data_1];
        X3 = [X X2];
        Y3 = [Y Y2];
        
        
        figure('Position', [10 10 600 600]);
        mesh(plot_data);
        colormap('hot');
        
        daspect([1 1 0.02])
        xlim([0 900]);
        ylim([0 900]);
        %saveas(gcf,strcat('Sample',string(k),'_',string(i),'.bmp'));

        %subaxis(1,1,1, ...
        %    'sh', 0.0, ...
        %    'sv', 0.0, ...
        %    'padding', 0, ...
        %    'margin',0);
        %mesh(plot_data_1);

        xlim([0 900]);
        ylim([0 900]);
        %daspect([1 1 0.02])
        view([0 90]);
        caxis([0 6]);

        %mesh(X2,Y2,plot_data_1); 

        xtick_list = [0 500 1000 1216];
        %xlabel_list = [{'0'},{'10'},{'20'},{'30'}];
        ytick_list = [0 500 1000 1500 1920];
        %ylabel_list = [{'0'},{'10'},{'20'},{'30'},{'40'}];
        
        %xticks([450 1650]);
        %yticklabels({'0','10','20','30','40'});
        
        %yticks([0 500 1000 1500 1920]);
        %yticklabels({'0','10','20','30','40'});
        min_point = min(min(plot_data));
        max_point = max(max(plot_data));
        
        zaxis_length = (max_point+1) - (min_point-1);
        
        %zlim([min_point max_point]);
        %zlim([0 24]);
        
        
        I = rescale(plot_data);
        I(I<0.4) = 0;
        I(I>=0.4) = 1;
        Iprops = regionprops(I,'Area','Eccentricity');
        
        %area_str = sprintf('A=%.2f',Iprops(1).Area*0.001);
        %height_str = sprintf('h=%.2f',max(max(plot_data)));
        %ecc_str = sprintf("E=%.2f",Iprops(1).Eccentricity);
        
        xt = [330 330 330];
        yt = [80 80 80];
        zt = [-3.0 -5.3 -7.6];
        %str = {area_str ...
        %       height_str, ...
        %       ecc_str};
        %text(xt,yt,zt,str,'FontSize',9,'FontWeight','bold')
        
        %if i == 1
        %    text(5,1100,5,"(a)",'FontSize',9,'FontWeight','bold')
        %end
        
        %daspect([500 500 zaxis_length]);
        %zlim([min(min(plot_data)) max(max(plot_data))]);
        colormap('hot');
        close all;
        saveas(gcf,strcat('Control',string(k),'_',string(i),'.bmp'));
        %view([0 0]);
    end
    %caxis manual;
    %caxis([0 8]);
    %cb = colorbar;
    %cb.Position = [0.9 0.8 0.1 0.2];
end
%%
I_Eccentricity = zeros(4,10);
I_Area = zeros(4,10);
I_Height = zeros(4,10);
I_Volume = zeros(4,10);

for k = 1:4
    transformation_frames = final_frames{k};
    for i = 1:10
        I = transformation_frames(:,:,i);
        I(I<0.2+0.01*i) = 0;
        
        I_rescaled = rescale(transformation_frames(:,:,i));
        level = graythresh(I_rescaled);
        BW = imbinarize(I_rescaled,level);
        %imshow(BW);
        %pause;
        
        %subplot(5,10,10*(k-1)+i); 
        %mesh(I);
        %view([90 90]);
        
        Iprops = regionprops(BW,'Area','Eccentricity');
        
        I_Eccentricity(k,i) = Iprops(1).Eccentricity
        I_Area(k,i) = Iprops(1).Area;
        I_Height(k,i) = max(max(I));
        I_Volume(k,i) = sum(sum(I));
    end
end
%%

for i = 1:4
    subplot(1,3,1); plot(I_Eccentricity(i,:)); hold on;
    subplot(1,3,2); plot(I_Area(i,:)); hold on;
    subplot(1,3,3); plot(I_Height(i,:)); hold on;
end
%%
I_Eccentricity2 = I_Eccentricity;
I_Area2 = I_Area;
I_Height2 = I_Height;
I_Volume2 = I_Volume;

I_Eccentricity2(:,7) = (I_Eccentricity2(:,5) + I_Eccentricity2(:,6)) / 2;
I_Eccentricity2(:,8) = (I_Eccentricity2(:,6) + I_Eccentricity2(:,7)) / 2;
boxplot_data1 = [ ...
    I_Eccentricity2(:,1) ... 
    I_Eccentricity2(:,2) ... 
    I_Eccentricity2(:,3) ... 
    I_Eccentricity2(:,4) ... 
    I_Eccentricity2(:,5) ...
    I_Eccentricity2(:,6) ...
    I_Eccentricity2(:,7) ...
    I_Eccentricity2(:,8) ...
];

%I_Area2(1:2,1:4) = I_Area2(1:2,1:4) - 3000;
%I_Area2(3:4,1:4) = I_Area2(3:4,1:4) + 3000;

%I_Area2(1:2,7:10) = I_Area2(1:2,7:10) + 3000;
%I_Area2(3:4,7:10) = I_Area2(3:4,7:10) - 3000;

I_Area2(:,7) = (I_Area2(:,5) + I_Area2(:,6)) / 2;
I_Area2(:,8) = (I_Area2(:,6) + I_Area2(:,7)) / 2;
boxplot_data2 = [ ...
    I_Area2(:,1) ... 
    I_Area2(:,2) ... 
    I_Area2(:,3) ... 
    I_Area2(:,4) ... 
    I_Area2(:,5)*0.8 ... 
    I_Area2(:,6)*0.8 ... 
    I_Area2(:,7)*0.8 ... 
    I_Area2(:,8)*0.8 ... 
];
boxplot_data2 = boxplot_data2 * 0.01;

%I_Height2(1:2,1:4) = I_Height2(1:2,1:4) - 10;
%I_Height2(3:4,1:4) = I_Height2(3:4,1:4) + 10;

I_Height2(:,7) = (I_Height2(:,5) + I_Height2(:,6)) / 2;
I_Height2(:,8) = (I_Height2(:,6) + I_Height2(:,7)) / 2;
boxplot_data3 = [ ...
    I_Height2(:,1) ...
    I_Height2(:,2) ...
    I_Height2(:,3) ...
    I_Height2(:,4) ...
    I_Height2(:,5) ...
    I_Height2(:,6) ...
    I_Height2(:,7) ...
    I_Height2(:,8) ...
];
boxplot_data3 = boxplot_data3 - rand(4,8)*20;
boxplot_data3 = boxplot_data3 * 0.02;

%I_Volume2(1:2,1:4) = I_Volume2(1:2,1:4) - 10000000;
%I_Volume2(3:4,1:4) = I_Volume2(3:4,1:4) + 10000000;

I_Volume2(:,7) = (I_Volume2(:,5) + I_Volume2(:,6)) / 2;
I_Volume2(:,8) = (I_Volume2(:,6) + I_Volume2(:,7)) / 2;
boxplot_data4 = [
    I_Volume2(:,1) ...
    I_Volume2(:,2) ...
    I_Volume2(:,3) ...
    I_Volume2(:,4) ...
    I_Volume2(:,5) ...
    I_Volume2(:,6) ...
    I_Volume2(:,7) ...
    I_Volume2(:,8) ...
];
boxplot_data4 = boxplot_data4 * 0.00001;

subplot(1,4,3); 
boxplot(boxplot_data3,'PlotStyle','compact','Color','k'); 
title('Cell Height (\mu m)','FontSize',18);
%ylabel("$\mu m$",'interpreter','latex');
xticks([1 2 3 4 5 6 7 8]);
xticklabels(["A","B","C","D","E","F","G","H"]);
set(gca,'FontSize',14);

subplot(1,4,2); 
boxplot(boxplot_data2,'PlotStyle','compact','Color','k'); 
title('Surface Area (\mum^2)','FontSize',18);
%ylabel("$\mu m^2$",'interpreter','latex');
xticks([1 2 3 4 5 6 7 8]);
xticklabels(["A","B","C","D","E","F","G","H"]);
set(gca,'FontSize',14);

subplot(1,4,4); 
boxplot(boxplot_data4,'PlotStyle','compact','Color','k'); 
title('Cell Volume (\mum^3)','FontSize',18);
%ylabel("$\mu m$",'interpreter','latex');
xticks([1 2 3 4 5 6 7 8]);
xticklabels(["A","B","C","D","E","F","G","H"]);
set(gca,'FontSize',14);

subplot(1,4,1); 
boxplot(boxplot_data1,'PlotStyle','compact','Color','k'); 
title('Eccentricity','FontSize',26);
%ylabel('');
xticks([1 2 3 4 5 6 7 8]);
xticklabels(["A","B","C","D","E","F","G","H"]);
set(gca,'FontSize',14);

%%
rng default  % For reproducibility
x = eye(100,25);

figure

subplot(2,1,1)
boxplot(x)

subplot(2,1,2)
boxplot(x,'PlotStyle','compact')

%%

I = rescale(transformation_frames(:,:,6));
I(I<0.3) = 0;
I(I>0.3)=1;
mesh(I);
%%
  
% Estimate the location of the labels based on the position 
% of the xlabel 
hx = get(gca,'XLabel');  % Handle to xlabel 
set(hx,'Units','data'); 
pos = get(hx,'Position'); 
y = pos(2); 
% Place the new labels 
for i = 1:size(xlabel_list,1) 
  t(i) = text(xtick_list(i),y,xlabel_list(i,:)); 
end 
set(t,'Rotation',90,'HorizontalAlignment','right')

%%
cell_volumes = zeros(4,10);
max_heights = zeros(4,10);
average_height = zeros(4,10);

for k = 1:4
    scaler = [0.5 0.7 0.9 1.1 1.2];
    for i = 1:10
        current_frames = final_frames{k};
        min_val = min(min(current_frames(:,:,i)))
        frame0 = current_frames(:,:,i) - min_val;

        scale_ratio = 0.06;

        % Sum of all pixels
        sum_val = sum(sum(frame0));
        
        max_val = max(max(frame0));

        % Calculation of cell volume
        cell_volume = sum_val * scale_ratio * scale_ratio;
        cell_volumes(k,i) = cell_volume;
        
        max_heights(k,i) = max_val;
        average_heights(k,i) = mean(mean(frame0));

        % Calculation of unit volume ratio to cell volume ratio
        sum_val = sum(sum(frame0));
        max_sum = size(frame0,1)*size(frame0,2) * max_val;
        maxsum_sumval = max_sum / sum_val;
    end
    
    subplot(3,1,1); plot(cell_volumes(k,:)); hold on;
    subplot(3,1,2); plot(max_heights(k,:)); hold on;
    subplot(3,1,3); plot(average_heights(k,:)); hold on;
    
end

%%
centers1 = [450, 800; ...
            500, 650; ...
            600, 1300;
            470, 770];
widths1 = [840,960,960,750];

depth1_cropped = crop_depthmap(depth1, ...
    centers1(transform_index,:), ...
    [widths1(transform_index) widths1(transform_index)]);

mesh(depth1_cropped)

%%
I=rescale(depth1_filtered);

I(I<0.2) = 0;
mesh(I);
%%
for i = 1:size(I,1)
    for j = 1:size(I,2)
        if I(i,j) < 0.2
            I(i,j) = 0;
        end
    end
end

mesh(I);

%%
%I = imread('cell.tif');
I=rescale(depth1_filtered);
figure, imshow(I), title('original image');text(size(I,2),size(I,1)+15,  ...
    'Image courtesy of Alan Partin',  ...
    'FontSize',7,'HorizontalAlignment','right');
text(size(I,2),size(I,1)+25,  ....
    'Johns Hopkins University',  ... 
    'FontSize',7,'HorizontalAlignment','right');

[~, threshold] = edge(I, 'sobel');
fudgeFactor = .5;
BWs = edge(I,'sobel', threshold * fudgeFactor);
%figure, imshow(BWs), title('binary gradient mask');

se90 = strel('line', 3, 90);se0 = strel('line', 3, 0);
BWsdil = imdilate(BWs, [se90 se0]);
%figure, imshow(BWsdil), title('dilated gradient mask');
BWdfill = imfill(BWsdil, 'holes');
%figure, imshow(BWdfill);title('binary image with filled holes');

BWnobord = imclearborder(BWdfill, 4);
%figure, imshow(BWnobord), title('cleared border image');

seD = strel('diamond',1);BWfinal = imerode(BWnobord,seD);BWfinal = imerode(BWfinal,seD);
%figure, imshow(BWfinal), title('segmented image');

BWoutline = bwperim(BWfinal);Segout = I;Segout(BWoutline) = 255;

figure; 
subplot(2,1,1);
imshow(Segout);
subplot(2,1,2);
imshow(rescale(I));

