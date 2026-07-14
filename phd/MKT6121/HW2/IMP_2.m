function varargout = IMP_2(varargin)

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
handles.output = hObject;

% Update handles structure
guidata(hObject, handles);

% --- Outputs from this function are returned to the command line.
function varargout = IMP_2_OutputFcn(hObject, eventdata, handles) 
% Get default command line output from handles structure
varargout{1} = handles.output;

% --- Executes on button press in pushbutton_readImage. "DOSYA OKU"
function pushbutton_readImage_Callback(hObject, eventdata, handles)

filename = get(handles.edit_filename,'string');

if ~isfile(filename)
    warndlg('Belirtilen dosya bulunamadi!','Warning');
    return;
    
end

I = imread(filename);
if size(I,3) > 1
    I = rgb2gray(I);
end

axes(handles.axes_image); imagesc(I); colormap gray;

% Calculate the histogram for the given image
histogram = imhist(I);

%[p1 p2 p3] = findExtrema(histogram,10,50,0);
%extrema = union(union(p1,p2),p3);

windowSize = 5;
h1 = filter(ones(1,windowSize)/windowSize,1,histogram);

axes(handles.axes_histogram); cla;
axes(handles.axes_histogram); plot(h1); xlim([1 256]); grid on;

[peaks, locs] = findpeaks(h1,'MinPeakDistance',25);
extrema = [1 locs' 255];

ylim([0 max(histogram)]);

LUT = zeros(1,256);

colors = [1 0 0; 0 1 0; 0 0 1; 1 1 0; 1 0 1; 0 1 1; 0.5 0.5 0; 0.5 0 0.5; 0 0.5 0.5];

for i = 1:size(extrema,2)-1
    p = patch([extrema(i) extrema(i) extrema(i+1) extrema(i+1)],[-100 100000 100000 -100],colors(i,:));
    set(p,'FaceAlpha',0.2)
    set(p,'EdgeColor','none');
    
    mean_value = floor((extrema(i+1)+extrema(i))/2);
    LUT(extrema(i):extrema(i+1)+1) = mean_value;
    
    hold on; plot([mean_value mean_value],[-100000,100000],'Color',colors(i,:));
end

I_thresh = intlut(I,uint8(LUT));
axes(handles.axes_threshImage); imagesc(I_thresh); colormap gray;

axes(handles.axes_LUT); cla;
axes(handles.axes_LUT); plot(LUT); xlim([1 256]); grid on;

%handles.dosya = dosya;
guidata(hObject, handles);
% hObject    handle to pushbutton_readImage (see GCBO)
% eventdata  reserved - to be defined in a future version of MATLAB
% handles    structure with handles and user data (see GUIDATA)

function edit_filename_Callback(hObject, eventdata, handles)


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
