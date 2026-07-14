v = VideoReader('Empty.avi');

f1 = read(v,1);
f2 = read(v,2);

means = [];

for i = 3:v.NumberOfFrames
    fd = f2 - f1;
    means = [means mean2(fd)];
    f1 = f2;
    f2 = read(v,i);
end

fd = f2 - f1;

imshow(fd);
%%
for i = 1:size(loc,2)
    frame = read(v,loc(i));
    disp(i);
    disp(strcat('frame',i,'.tif'));
    imwrite(frame,strcat('frame',num2str(i),'.tif'));
end