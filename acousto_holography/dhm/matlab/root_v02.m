x=-5:0.01:5;
y=-5:0.01:5;

t=5;
w=1.3;
k=1.3;
 v
[X,Y]=meshgrid(x+5*ones(size(x)),y);
%R=(X.^2+Y.^2)^1/2+((X-ones(size(X))).^2+Y.^2)^1/2;
R1=(X.^2+Y.^2)^1/2;%+((X-10*ones(size(X))).^2+Y.^2)^1/2;
u1=20*cos(k*R1+w*t);

[X,Y]=meshgrid(x,y-5*ones(size(x)));
R2=(X.^2+Y.^2)^1/2;%+((X+10*ones(size(X))).^2+Y.^2)^1/2;
u2=20*cos(k*R2+w*t);

surf(X,Y,u1+u2);
view([0 20]);
daspect([1 1 100]);
shading interp;
%%
clear; clc;

for m = 4:7
data_path = convertStringsToChars(strcat('G:\Data\11_IzmirWoundModel\',string(m),'\'));
data_dir = dir(data_path);

for i = 3:size(data_dir,1)
    file_path = strcat(data_path,data_dir(i).name);
    trimmed_name = data_dir(i).name(1:size(data_dir(i).name,2)-4);
    extension = file_path(max(1,strlength(file_path)-3):strlength(file_path));
    disp(trimmed_name);
    
    if strcmp(extension,'.avi')
        video_reader = VideoReader(file_path);
        
        % Extract frames
        frames = read(video_reader);
        frames = squeeze(frames(:,:,1,1:2:size(frames,4)));

        % Calculate the intensity vector
        point = [10 10];
        intensity_vector = squeeze(frames(point(1),point(2),:));
        
        frame_count = size(frames,3);
        
        % Fit a sinusoidal function over the intensity values
        x = 1:frame_count;
        s = sinefit(x,double(intensity_vector'));

        % Parameters of the sinusoidal function
        offset = s(1);
        amplitude = s(2);
        frequency = s(3);
        phase_shift = s(4);
        period = 1 / frequency;
        
        X = double(intensity_vector);
        Y = lowpass(X,20,1e3);
        y_plot = amplitude * sin(2*pi*frequency*x + phase_shift) + offset;

        figure('Position',[10 10 1920 1080]);
        plot(x,Y,'LineWidth',2); hold on; 
        plot(x,intensity_vector); hold on; 
        plot(x,y_plot,'LineWidth',2);
        legend(["Signal","LPF Signal","Sinusoidal"]);
        
        output_path = strcat(data_path,'Export\',trimmed_name,'_Plot.tiff');
        saveas(gcf,output_path);
        close all;
        
        step_count = frame_count / period;
        
        figure('Position',[10 10 1920 1080]);
        [depth, amplitude] = Reconstructor.Reconstruct(double(squeeze(frames(:,:,:))), step_count); 
        mesh(depth);
        view([0 90]);
        xlim([1 1920]);
        ylim([1 1080]);
        
        save(strcat(data_path,'Export\',trimmed_name,'_Depth.mat'),'depth')
        output_path = strcat(data_path,'Export\',trimmed_name,'_Mesh.tiff');
        saveas(gcf,output_path);
        %exportgraphics(gcf,output_path,'Resolution',600);
        close all;
    end
end
end
%%

%plot(intensity_vector); hold on; plot(y_plot);
%%
X = fft(intensity_vector);
X(1:200) = 0; X(218:size(X,1)) = 0;
Y = ifftshift(X);
subplot(1,2,1);
plot(abs(X)/415);
subplot(1,2,2);
plot(Y)
%%