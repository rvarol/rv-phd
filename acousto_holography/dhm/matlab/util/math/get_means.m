function [means] = get_means(filename)
    v = VideoReader(filename);

    f1 = read(v,1);
    f2 = read(v,2);

    means = [];

    for i = 3:v.NumberOfFrames
        fd = f2 - f1;
        means = [means mean2(fd)];
        f1 = f2;
        f2 = read(v,i);
    end
end

