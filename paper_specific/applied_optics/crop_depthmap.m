function cropped_depthmap = crop_depthmap(input_depthmap, center, width)

cropped_depthmap = input_depthmap( ...
    center(1)-width(1)/2:center(1)+width(1)/2, ...
    center(2)-width(2)/2:center(2)+width(2)/2);

end

