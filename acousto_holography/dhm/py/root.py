from Reconstructor import Reconstructor
from PIL import Image
import numpy as np

# Frames = FrameParser.ParseFramesFromVideoReader(v,1:3:3000);

data_folder = '.\\SampleData\\'

image = Image.open(data_folder + '0.tiff').convert('L')

data = np.zeros((image.size[1], image.size[0], 5))

data[:, :, 0] = np.asarray(Image.open(data_folder + '0.tiff').convert('L'))
data[:, :, 1] = np.asarray(Image.open(data_folder + '1.tiff').convert('L'))
data[:, :, 2] = np.asarray(Image.open(data_folder + '2.tiff').convert('L'))
data[:, :, 3] = np.asarray(Image.open(data_folder + '3.tiff').convert('L'))
data[:, :, 4] = np.asarray(Image.open(data_folder + '4.tiff').convert('L'))

depth = Reconstructor.reconstruct(data, 0.1)

# print(image.format)
# print(image.size)
# show the image
# image.show()

#depth = Reconstructor.reconstruct(double(Frames),0.1);
