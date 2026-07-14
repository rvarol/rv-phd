function applyThreshold(handles)

dosya = handles.dosya;
image_dimension = size(size(dosya),2);

if image_dimension == 2
    rThreshold = str2double(get(handles.edit_threshR,'String'));
    rChannel = dosya(:,:,1);
    rChannel(rChannel < rThreshold) = 0;
    axes(handles.axes_threshR); image(rChannel);
elseif image_dimension == 3
    rThreshold = str2double(get(handles.edit_threshR,'String'));
    gThreshold = str2double(get(handles.edit_threshG,'String'));
    bThreshold = str2double(get(handles.edit_threshB,'String'));

    rChannel = dosya(:,:,1);
    gChannel = dosya(:,:,2);
    bChannel = dosya(:,:,3);

    rChannel(rChannel < rThreshold) = 0; rChannel(rChannel >= rThreshold) = 255;
    gChannel(gChannel < gThreshold) = 0; gChannel(gChannel >= gThreshold) = 255;
    bChannel(bChannel < bThreshold) = 0; bChannel(bChannel >= bThreshold) = 255;

    axes(handles.axes_threshR); image(rChannel);
    axes(handles.axes_threshG); image(gChannel);
    axes(handles.axes_threshB); image(bChannel);
end

end