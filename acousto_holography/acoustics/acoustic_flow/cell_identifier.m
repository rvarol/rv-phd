classdef CellIdentifier
    properties (GetAccess = public, SetAccess = private)
        CellMap;
        LastIndex = 1;
    end
    methods
        function obj = CellIdentifier()
            keys = 1;
            values = zeros(1,2);
            
            obj.CellMap = containers.Map(keys,values);
        end
        
        function RegisterPositions(obj,positionArray)
            for i = 1:size(positionArray,1)
                registered = 0;
                
                for j = 1:size(obj.CellMap.keys,2)
                    cellKeys = cell2mat(obj.CellMap.keys);
                    %disp(cellKeys(j))
                    oldPosition = obj.CellMap(cellKeys(j));
                    newPosition = positionArray(i,:);
                    posDiff = norm(newPosition - oldPosition);
                    
                    if posDiff < 50
                        obj.CellMap(cellKeys(j)) = [obj.CellMap(cellKeys(j)); newPosition];
                        registered = 1;
                    end
                end
                
                if ~registered
                    obj.LastIndex = obj.LastIndex + 1;
                    obj.CellMap(obj.LastIndex) = newPosition;
                end
            end
        end
        
        function PrintCellMap(obj)
            cellKeys = cell2mat(obj.CellMap.keys);
            
            for i = 1:size(cellKeys,2)
                disp(obj.CellMap(cellKeys(i)));
            end
        end
        
        function retVector = GetPositionVector(obj,index)
            if obj.CellMap.isKey(index)
                retVector = obj.CellMap(index);
            else
                retVector = zeros(2,1);
            end
        end
    end
end