import numpy as np
from PIL import Image

class FrameParser():
    @staticmethod
    def ParseFramesFromFiles(file_list):
        frames = None

        for idx,image_file in enumerate(file_list):
            current_image = Image.open(image_file).convert('L')
            
            if frames is None:
                frames = np.zeros((current_image.height,
                                current_image.width,
                                len(file_list)))
            
            frames[:,:,idx] = np.asarray(current_image)

        #frames = np.zeros(512,512,len(file_list))
        #for image_file in file_list:
        #    current_image = Image.open(image_file).convert('L')

        return frames