classdef HXP50 < handle
    %HXP50 Summary of this class goes here
    %   Detailed explanation goes here
    
    properties(GetAccess = 'public', SetAccess = 'public')
        tcpConnection
        setX
        setY
        setZ
        setU
        setV
        setW
    end
    
    methods
        function obj = HXP50(ipAddress,port)
            obj.tcpConnection = tcpip(ipAddress,port);
            fopen(obj.tcpConnection);
            obj.setX = 0;
            obj.setY = 0;
            obj.setZ = 0;
            obj.setU = 0;
            obj.setV = 0;
            obj.setW = 0;
        end
        
        function HomeSearch(obj)
            %METHOD1 Summary of this method goes here
            %   Detailed explanation goes here
            fprintf(obj.tcpConnection,"GroupInitialize(HEXAPOD)");
            fprintf(obj.tcpConnection,"GroupHomeSearch(HEXAPOD)");
        end
        
        function ZeroPos(obj)
            fprintf(obj.tcpConnection,"HexapodMoveAbsolute(HEXAPOD,Work,0,0,0,0,0,0)");
            obj.setX = 0; obj.setY = 0; obj.setZ = 0;
            obj.setU = 0; obj.setV = 0; obj.setW = 0;
        end
        
        function MoveRelative(obj,dX,dY,dZ,dU,dV,dW)
            obj.setX = obj.setX + dX; 
            obj.setY = obj.setY + dY; 
            obj.setZ = obj.setZ + dZ;
            obj.setU = obj.setU + dU;
            obj.setV = obj.setV + dV; 
            obj.setW = obj.setW + dW;
            sprintf("HexapodMoveAbsolute(HEXAPOD,Work,%f,%f,%f,%f,%f,%f)", ...
                obj.setX,obj.setY,obj.setZ,obj.setU,obj.setV,obj.setW)
            fprintf(obj.tcpConnection,sprintf("HexapodMoveAbsolute(HEXAPOD,Work,%f,%f,%f,%f,%f,%f)", ...
                obj.setX,obj.setY,obj.setZ,obj.setU,obj.setV,obj.setW));
            obj.setX
        end
    end
end

