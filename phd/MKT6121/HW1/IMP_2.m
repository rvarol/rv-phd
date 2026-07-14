function varargout = IMP_2(varargin)
% IMP_2 MATLAB code for IMP_2.fig
%      IMP_2, by itself, creates a new IMP_2 or raises the existing
%      singleton*.
%
%      H = IMP_2 returns the handle to a new IMP_2 or the handle to
%      the existing singleton*.
%
%      IMP_2('CALLBACK',hObject,eventData,handles,...) calls the local
%      function named CALLBACK in IMP_2.M with the given input arguments.
%
%      IMP_2('Property','Value',...) creates a new IMP_2 or raises the
%      existing singleton*.  Starting from the left, property value pairs are
%      applied to the GUI before IMP_2_OpeningFcn gets called.  An
%      unrecognized property name or invalid value makes property application
%      stop.  All inputs are passed to IMP_2_OpeningFcn via varargin.
%
%      *See GUI Options on GUIDE's Tools menu.  Choose "GUI allows only one
%      instance to run (singleton)".
%
% See also: GUIDE, GUIDATA, GUIHANDLES

% Edit the above text to modify the response to help IMP_2

% Last Modified by GUIDE v2.5 22-Mar-2021 12:51:17

% Begin initialization code - DO NOT EDIT
gui_Singleton = 1;
gui_State = struct('gui_Name',       mfilename, ...
                   'gui_Singleton',  gui_Singleton, ...
                   'gui_OpeningFcn', @IMP_2_OpeningFcn, ...
                   'gui_OutputFcn',  @IMP_2_OutputFcn, ...
                   'gui_LayoutFcn',  [] , ...
                   'gui_Callback',   []);
if nargin && ischar(varargin{1})
    gui_State.gui_Callback = str2func(varargin{1});
end

if nargout
    [varargout{1:nargout}] = gui_mainfcn(gui_State, varargin{:});
else
    gui_mainfcn(gui_State, varargin{:});
end
% End initialization code - DO NOT EDIT


% --- Executes just before IMP_2 is made visible.
function IMP_2_OpeningFcn(hObject, eventdata, handles, varargin)
% This function has no output args, see OutputFcn.
% hObject    handle to figure
% eventdata  reserved - to be defined in a future version of MATLAB
% handles    structure with handles and user data (see GUIDATA)
% varargin   command line arguments to IMP_2 (see VARARGIN)

% Choose default command line output for IMP_2
handles.output = hObject;
% clear all
% clc
% clf


% Update handles structure
guidata(hObject, handles);

set(handles.pushbutton_threshold,'Enable','off');
set(handles.slider_threshR,'Enable','off');
set(handles.slider_threshG,'Enable','off');
set(handles.slider_threshB,'Enable','off');
set(handles.edit_threshR,'Enable','off');
set(handles.edit_threshG,'Enable','off');
set(handles.edit_threshB,'Enable','off');
% UIWAIT makes IMP_2 wait for user response (see UIRESUME)
% uiwait(handles.figure1);


% --- Outputs from this function are returned to the command line.
function varargout = IMP_2_OutputFcn(hObject, eventdata, handles) 
% varargout  cell array for returning output args (see VARARGOUT);
% hObject    handle to figure
% eventdata  reserved - to be defined in a future version of MATLAB
% handles    structure with handles and user data (see GUIDATA)

% Get default command line output from handles structure
varargout{1} = handles.output;


% --- Executes on button press in pushbutton_readImage. "DOSYA OKU"
function pushbutton_readImage_Callback(hObject, eventdata, handles)

filename = get(handles.edit_filename,'string');

if ~isfile(filename)
    warndlg('Belirtilen dosya bulunamadi!','Warning');
    return;
end

dosya = imread(filename);

axes(handles.axes_image);
imagesc(dosya);
colormap gray

[satir sutun] = size(dosya);

image_dimension = size(size(dosya),2);

set(handles.pushbutton_threshold,'Enable','on');
if image_dimension == 2
    histogram = imhist(dosya);
    
    axes(handles.axes_histogramR); plot(histogram); xlim([1 256]); grid on;
    axes(handles.axes_histogramG); plot(zeros(1,256)); xlim([1 256]); grid on;
    axes(handles.axes_histogramB); plot(zeros(1,256)); xlim([1 256]); grid on;
    
    set(handles.text_histogramR, 'String', 'Histogram (Gray)');
    set(handles.text_threshR, 'String', 'Gray:');
    set(handles.slider_threshR,'Enable','on');
    set(handles.slider_threshG,'Enable','off');
    set(handles.slider_threshB,'Enable','off');
    set(handles.edit_threshR,'Enable','on');
    set(handles.edit_threshG,'Enable','off');
    set(handles.edit_threshB,'Enable','off');
elseif image_dimension == 3
    histogram_r = imhist(dosya(:,:,1));
    histogram_g = imhist(dosya(:,:,2));
    histogram_b = imhist(dosya(:,:,3));
    
    axes(handles.axes_histogramR); plot(histogram_r); xlim([1 256]); grid on;
    axes(handles.axes_histogramG); plot(histogram_g); xlim([1 256]); grid on;
    axes(handles.axes_histogramB); plot(histogram_b); xlim([1 256]); grid on;
    
    set(handles.text_histogramR, 'String', 'Histogram (R)');
    set(handles.text_threshR, 'String', 'R:');
    set(handles.slider_threshG,'Enable','on');
    set(handles.slider_threshB,'Enable','on');
    set(handles.edit_threshG,'Enable','on');
    set(handles.edit_threshB,'Enable','on');
end

axes(handles.axes_threshR); image(255*ones(satir,sutun));
axes(handles.axes_threshG); image(255*ones(satir,sutun));
axes(handles.axes_threshB); image(255*ones(satir,sutun));

handles.dosya = dosya;
guidata(hObject, handles);
% hObject    handle to pushbutton_readImage (see GCBO)
% eventdata  reserved - to be defined in a future version of MATLAB
% handles    structure with handles and user data (see GUIDATA)


% --- Executes on button press in pushbutton_threshold. "E??KLE"
function pushbutton_threshold_Callback(hObject, eventdata, handles)
% hObject    handle to pushbutton_threshold (see GCBO)
% eventdata  reserved - to be defined in a future version of MATLAB
% handles    structure with handles and user data (see GUIDATA)
applyThreshold(handles);

% histogram = hist(uint8(dosya_2));
% axes(handles.axes_threshR);

% for i=1:satir
%     for j=1:sutun
%         gray_value= handles.dosya(i,j);
%         if gray_value<esik
%             dosya_2(i,j)=0;
%         else
%             dosya_2(i,j)=255;
%         end
%     end
% end
% axes(handles.axes_threshR);
% % imagesc(dosya_2)
% image(dosya_2)
% 
% handles.satir     = satir;
% handles.sutun     = sutun;
% guidata(hObject, handles);
% colormap jet


%%"ESIK DEGERI KUTUSU"
function edit_threshR_Callback(hObject, eventdata, handles) 
% hObject    handle to edit_threshR (see GCBO)
% eventdata  reserved - to be defined in a future version of MATLAB
% handles    structure with handles and user data (see GUIDATA)
edit_value = get(handles.edit_threshR, 'String');
[slider_value, status] = str2num(edit_value);

if status
    if slider_value > 255
        set(handles.edit_threshR, 'String', '255');
        slider_value = 255;
    elseif slider_value < 0
        set(handles.edit_threshR, 'String', '0');
        slider_value = 0;
    end
    
    set(handles.slider_threshR, 'value', slider_value);
else
    warndlg('Hatali esik degeri!','Warning');
    
    set(handles.edit_threshR, 'String', '128');
    set(handles.slider_threshR, 'value', 128);
end

% Hints: get(hObject,'String') returns contents of edit_threshR as text
%        str2double(get(hObject,'String')) returns contents of edit_threshR as a double

% --- Executes during object creation, after setting all properties.
function edit_threshR_CreateFcn(hObject, eventdata, handles)
% hObject    handle to edit_threshR (see GCBO)
% eventdata  reserved - to be defined in a future version of MATLAB
% handles    empty - handles not created until after all CreateFcns called

% Hint: edit controls usually have a white background on Windows.
%       See ISPC and COMPUTER.
if ispc && isequal(get(hObject,'BackgroundColor'), get(0,'defaultUicontrolBackgroundColor'))
    set(hObject,'BackgroundColor','white');
end

% --- Executes on slider movement. "KAYAN CUBUK"
function slider_threshR_Callback(hObject, eventdata, handles)
% hObject    handle to slider_threshR (see GCBO)
% eventdata  reserved - to be defined in a future version of MATLAB
% handles    structure with handles and user data (see GUIDATA)

% Hints: get(hObject,'Value') returns position of slider
%        get(hObject,'Min') and get(hObject,'Max') to determine range of slider
slider_value = ceil(get(handles.slider_threshR,'Value'));
set(handles.edit_threshR, 'String', string(slider_value));
applyThreshold(handles);

% if sld>handles.sutun
%     sld=handles.sutun;
% end;
% 
% esik          = sld;
% 
% for i=1:handles.satir
%     for j=1:handles.sutun
%         gray_value= handles.dosya(i,j);
%         if gray_value<esik
%             dosya_2(i,j)=0;
%         else
%             dosya_2(i,j)=255;
%         end
%     end
% end
% set(handles.slider_threshR,'sliderstep',[1/handles.satir 1/handles.sutun]);
% set(handles.edit_threshR,'string',sld);
% 
% axes(handles.axes_threshR);
% imagesc(dosya_2)

% --- Executes during object creation, after setting all properties.
function slider_threshR_CreateFcn(hObject, eventdata, handles)
% hObject    handle to slider_threshR (see GCBO)
% eventdata  reserved - to be defined in a future version of MATLAB
% handles    empty - handles not created until after all CreateFcns called

% Hint: slider controls usually have a light gray background.
if isequal(get(hObject,'BackgroundColor'), get(0,'defaultUicontrolBackgroundColor'))
    set(hObject,'BackgroundColor',[.9 .9 .9]);
end



function edit_threshG_Callback(hObject, eventdata, handles)
% hObject    handle to edit_threshG (see GCBO)
% eventdata  reserved - to be defined in a future version of MATLAB
% handles    structure with handles and user data (see GUIDATA)

% Hints: get(hObject,'String') returns contents of edit_threshG as text
%        str2double(get(hObject,'String')) returns contents of edit_threshG as a double
edit_value = get(handles.edit_threshG, 'String');
[slider_value, status] = str2num(edit_value);

if status
    if slider_value > 255
        set(handles.edit_threshG, 'String', '255');
        slider_value = 255;
    elseif slider_value < 0
        set(handles.edit_threshG, 'String', '0');
        slider_value = 0;
    end
    
    set(handles.slider_threshB, 'value', slider_value);
else
    warndlg('Hatali esik degeri!','Warning');
    
    set(handles.edit_threshG, 'String', '128');
    set(handles.slider_threshB, 'value', 128);
end

% --- Executes during object creation, after setting all properties.
function edit_threshG_CreateFcn(hObject, eventdata, handles)
% hObject    handle to edit_threshG (see GCBO)
% eventdata  reserved - to be defined in a future version of MATLAB
% handles    empty - handles not created until after all CreateFcns called

% Hint: edit controls usually have a white background on Windows.
%       See ISPC and COMPUTER.
if ispc && isequal(get(hObject,'BackgroundColor'), get(0,'defaultUicontrolBackgroundColor'))
    set(hObject,'BackgroundColor','white');
end



function edit_threshB_Callback(hObject, eventdata, handles)
% hObject    handle to edit_threshB (see GCBO)
% eventdata  reserved - to be defined in a future version of MATLAB
% handles    structure with handles and user data (see GUIDATA)

% Hints: get(hObject,'String') returns contents of edit_threshB as text
%        str2double(get(hObject,'String')) returns contents of edit_threshB as a double
edit_value = get(handles.edit_threshB, 'String');
[slider_value, status] = str2num(edit_value);

if status
    if slider_value > 255
        set(handles.edit_threshB, 'String', '255');
        slider_value = 255;
    elseif slider_value < 0
        set(handles.edit_threshB, 'String', '0');
        slider_value = 0;
    end
    
    set(handles.slider_threshB, 'value', slider_value);
else
    warndlg('Hatali esik degeri!','Warning');
    
    set(handles.edit_threshB, 'String', '128');
    set(handles.slider_threshB, 'value', 128);
end

% --- Executes during object creation, after setting all properties.
function edit_threshB_CreateFcn(hObject, eventdata, handles)
% hObject    handle to edit_threshB (see GCBO)
% eventdata  reserved - to be defined in a future version of MATLAB
% handles    empty - handles not created until after all CreateFcns called

% Hint: edit controls usually have a white background on Windows.
%       See ISPC and COMPUTER.
if ispc && isequal(get(hObject,'BackgroundColor'), get(0,'defaultUicontrolBackgroundColor'))
    set(hObject,'BackgroundColor','white');
end

% --- Executes on slider movement.
function slider_threshB_Callback(hObject, eventdata, handles)
% hObject    handle to slider_threshB (see GCBO)
% eventdata  reserved - to be defined in a future version of MATLAB
% handles    structure with handles and user data (see GUIDATA)

% Hints: get(hObject,'Value') returns position of slider
%        get(hObject,'Min') and get(hObject,'Max') to determine range of slider
slider_value = ceil(get(handles.slider_threshB,'Value'));
set(handles.edit_threshB, 'String', string(slider_value));
applyThreshold(handles);

% --- Executes during object creation, after setting all properties.
function slider_threshB_CreateFcn(hObject, eventdata, handles)
% hObject    handle to slider_threshB (see GCBO)
% eventdata  reserved - to be defined in a future version of MATLAB
% handles    empty - handles not created until after all CreateFcns called

% Hint: slider controls usually have a light gray background.
if isequal(get(hObject,'BackgroundColor'), get(0,'defaultUicontrolBackgroundColor'))
    set(hObject,'BackgroundColor',[.9 .9 .9]);
end


% --- Executes on slider movement.
function slider_threshG_Callback(hObject, eventdata, handles)
% hObject    handle to slider_threshB (see GCBO)
% eventdata  reserved - to be defined in a future version of MATLAB
% handles    structure with handles and user data (see GUIDATA)

% Hints: get(hObject,'Value') returns position of slider
%        get(hObject,'Min') and get(hObject,'Max') to determine range of slider
slider_value = ceil(get(handles.slider_threshG,'Value'));
set(handles.edit_threshG, 'String', string(slider_value));
applyThreshold(handles);

% --- Executes during object creation, after setting all properties.
function slider_threshG_CreateFcn(hObject, eventdata, handles)
% hObject    handle to slider_threshB (see GCBO)
% eventdata  reserved - to be defined in a future version of MATLAB
% handles    empty - handles not created until after all CreateFcns called

% Hint: slider controls usually have a light gray background.
if isequal(get(hObject,'BackgroundColor'), get(0,'defaultUicontrolBackgroundColor'))
    set(hObject,'BackgroundColor',[.9 .9 .9]);
end



function edit_filename_Callback(hObject, eventdata, handles)
% hObject    handle to edit_filename (see GCBO)
% eventdata  reserved - to be defined in a future version of MATLAB
% handles    structure with handles and user data (see GUIDATA)

% Hints: get(hObject,'String') returns contents of edit_filename as text
%        str2double(get(hObject,'String')) returns contents of edit_filename as a double


% --- Executes during object creation, after setting all properties.
function edit_filename_CreateFcn(hObject, eventdata, handles)
% hObject    handle to edit_filename (see GCBO)
% eventdata  reserved - to be defined in a future version of MATLAB
% handles    empty - handles not created until after all CreateFcns called

% Hint: edit controls usually have a white background on Windows.
%       See ISPC and COMPUTER.
if ispc && isequal(get(hObject,'BackgroundColor'), get(0,'defaultUicontrolBackgroundColor'))
    set(hObject,'BackgroundColor','white');
end
