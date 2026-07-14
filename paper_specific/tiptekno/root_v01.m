%
extract_indices = 13:13;

for i = extract_indices
    CurrentFileName = FileNames{i};
    StrippedFileName = extractBetween(CurrentFileName,29,strlength(CurrentFileName)-4);
    
    CurrentDepth = DHMUtility.ReconstructPhaseSteppingVideo(IntensityVectors{i}, ...
                                                            FileNames{i}, ...
                                                            XLimits(i,:));

    FilePath = extractBetween(CurrentFileName,1,28);
    save(strcat(FilePath,StrippedFileName),'CurrentDepth','-v7.3');
end

%%
%
load("G:\\Data\\H2O2_Experiments\\Movie-56-Movie Export-01.mat");
%%
imshow(rescale(CurrentDepth(:,:,1)));
points = ginput(5);
%%
miny = 0;
maxy = 0;

for i = 1:size(points,1)
    plot_line = squeeze(CurrentDepth(floor(points(i,2)),floor(points(i,1)),:));
    plot_line = plot_line(93:217);
    plot_line = plot_line - mean(plot_line);
    
    time_info = (1:size(plot_line,1)) * 0.025;
    
    plot(time_info, ...
         plot_line, ...
         'LineWidth',1.2);
     
    plot_line = lowpass(plot_line,170,1e3);
    
    miny = min(miny,min(plot_line));
    maxy = max (maxy,max(plot_line));
     
    xlim([0 max(time_info)]);
    hold on;
end

ylim([miny-0.2 maxy+0.2]);

ylabel("Displacement (um)");
xlabel("Time (s)")

set(gca,'FontSize',14);

title("Vibration of Cells Not Treated With H2O2");

%%
%
load("G:\\Data\\H2O2_Experiments\\Movie-72-Movie Export-14.mat");
%%
imshow(rescale(CurrentDepth(:,:,1)));
points = ginput(5);
%%
miny = 0;
maxy = 0;

for i = 1:size(points,1)
    plot_line = squeeze(CurrentDepth(floor(points(i,2)),floor(points(i,1)),:));
    plot_line = plot_line(1:83);
    plot_line = plot_line - mean(plot_line);
    
    time_info = (1:size(plot_line,1)) * 0.025;
    
    plot_line = lowpass(plot_line,170,1e3);
    
    plot(time_info, ...
         plot_line, ...
         'LineWidth',1.2);
     
    miny = min(miny,min(plot_line));
    maxy = max (maxy,max(plot_line));
     
    xlim([0 max(time_info)]);
    hold on;
end

ylim([miny-0.2 maxy+0.2]);

ylabel("Displacement (um)");
xlabel("Time (s)")
set(gca,'FontSize',14);
title("Vibration of Cells Treated With 0.5 mM H2O2");

%%
%
load("G:\\Data\\H2O2_Experiments\\Movie-88-Movie Export-28.mat");
%%
imshow(rescale(CurrentDepth(:,:,1)));
points = ginput(5);
%%
miny = 0;
maxy = 0;

for i = 1:size(points,1)
    plot_line = squeeze(CurrentDepth(floor(points(i,2)),floor(points(i,1)),:));
    plot_line = plot_line(103:156);
    plot_line = plot_line - mean(plot_line);
    
    time_info = (1:size(plot_line,1)) * 0.025;
    plot_line = lowpass(plot_line,200,7e2);
    
    
    plot(time_info, ...
         plot_line, ...
         'LineWidth',1.2);
     
    miny = min(miny,min(plot_line));
    maxy = max (maxy,max(plot_line));
     
    xlim([0 max(time_info)]);
    hold on;
end

ylim([miny-0.2 maxy+0.2]);

ylabel("Displacement (um)");
xlabel("Time (s)")
set(gca,'FontSize',14);
title("Vibration of Cells Treated With 1 mM H2O2");
%%
