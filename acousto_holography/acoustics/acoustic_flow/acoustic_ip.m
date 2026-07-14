%vidReader=VideoReader('C:\Users\EDANUR\Desktop\aa_Trim.mp4');

frames = readFramesFromVideo('ctc_90khz.mp4', 1:20:900);
scale = 1/3000; % mm/pixel
videoPlayer = vision.VideoPlayer('Position',[100 100 600 400]);
oldPoints = [];
pause on;

%%
for i = 1:18
    disp(i);
imshow(rescale(frames(:,:,:,i)));
pause(0.05);
end


%%
clc;
oldPoints = [];
velocityHistory = [];
plotFigures = 0;

if plotFigures
    figure('units','normalized','outerposition',[0 0 1 1]);
end

rp = CellIdentifier();

for i = 1:18
    
    
    frameRGB=rescale(frames(:,:,1,i));
    J = frameRGB(150:end-150,50:end-50);
    %J = imcrop(frameRGB,[50 80 500 400]);
    
    Ibw = CellDetector.MorphologicalDetection(J);
    %Ibw = CellDetector.GVFDetection(J);
    
    %S = regionprops(label, 'Area');
    %bw2 = ismember(label,  find([S.Area] <= 150));
 
    stats = regionprops('table',Ibw,'Centroid','MajorAxisLength','MinorAxisLength');
    %allArea = [stats.Area];
    %idx = find([stats.Area] <80);
    
    
    centers = stats.Centroid;
    centerCount =  size(centers,1);
    diameters = mean([stats.MajorAxisLength stats.MinorAxisLength],2);
    radii = diameters/2;
    alan=3.14*sqrt(radii);
    
    xa=centers(:,1);
    ya=centers(:,2);
     points = table2array(stats);
     cell_number = 1;
    
     velocities = zeros(centerCount,1);
     
     for j = 1:centerCount
         if size(oldPoints,1) >= j
            velocities(j) = sqrt((points(j,1) - oldPoints(j,1))^2 + (points(j,2) - oldPoints(j,2))^2);
         else
            velocities(j) = 0;
         end
     end
     
     velocities = velocities * 20 * scale; % pixels/frame * frame/seconds * mm/pixels
     
     RGB = insertObjectAnnotation(J,'rectangle', [xa-10 ya-10 ones(centerCount,1)*30 ones(centerCount,1)*30],velocities,'TextBoxOpacity',0.9,'FontSize',18);
     
     if plotFigures
         subplot(1,2,1);
         imshow(RGB);
     end
     
     rp.RegisterPositions(centers);
     
     pause(0.1);
   
     oldPoints = points;
    
   % bigBlobs = J - bwareaopen(J, 50);
   % L = labelmatrix(J);
    %BW2 = ismember(L, find([J.Area] >= 10));
   % S = regionprops(label, 'Area');
    %bw2 = ismember(label,  find([S.Area] <= 50&[S.Area]>5));
  %  BW2 = ismember(L, find([J.Area] >= 10));

    pause(0.1)
  %hold on;
 
    %  eda=insertText(label,[23 373 60 66;35 185 77 81;77 107 59 26],vel,'FontSize',18,'BoxColor','r');
    
    velocityHistory = [velocityHistory velocities(1)];
    
    if plotFigures
        subplot(1,2,2);
        %plot(xa(1),ya(1),'b*')
        plot(velocityHistory);
    end
  
    hold on;
    grid on;

    %plot(alan,'b')
    %hold off
    %clf();
    
   % saveas(gcf,sprintf('figure%d.png',i));
    
end

%%
styles = ['b*','r*','p*','y*'];

imshow(RGB);
hold on;
    
for i = 1:9
    posVector = rp.GetPositionVector(i);

    plot(posVector(:,1),posVector(:,2),styles(1))
    hold on;
end

