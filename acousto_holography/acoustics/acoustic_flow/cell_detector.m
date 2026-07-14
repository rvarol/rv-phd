classdef CellDetector
    methods (Static)
        function outputFrame = MorphologicalDetection(inputFrame)
            bw6 = edge(inputFrame,'canny',0.4,0.6);
            darkCellValue = 5;
            noDarkCell = imextendedmax(inputFrame, 50);
            id = imdilate(bw6,strel('line',10,10));
            
            min_area = 170;
            max_area = 1500;

            filtered_id = bwareaopen(id,min_area);
            filtered_id = filtered_id - bwareaopen(filtered_id,max_area);

            outputFrame = bwlabel(filtered_id);
        end
        
        function outputFrame = GVFDetection(inputFrame, threshold)
            gvf = RVL.GradientVectorFlow();
            [U,V] = gvf.Calculate(J);
            
            Idiv = divergence(U,V);
            Ibw = imbinarize(rescale(Idiv),threshold);
        end
    end
end