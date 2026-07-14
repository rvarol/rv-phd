import sys,time
#import pylab

from hxp_drivers import XPS



class myError(Exception):
    def __init__(self, value):
        self.value = value
        
    def __str__(self):
        return repr(self.value)

# end class myError()

class Hexapod(object):
    def __init__(self, ipaddr='192.168.254.254', port=5001, timeout=1000):
        self._myhxp = XPS()
        self._sockid = XPS()
        
        #print(dir(self._myhxp)
        
        # Open a socket
        self._sockid = self._myhxp.TCP_ConnectToServer(ipaddr, port, timeout)
        result = 0
        if result == 0 :
            print('Open ', ipaddr, ":", port, " => Successful")
        else:
            print('Open ', ipaddr, ":", port, " => failure ", result)
        #print(self._myhxp.TestTCP(self._sockid, 'OK')

       
    def FirmwareVersionGet(self):
        result, version = self._myhxp.FirmwareVersionGet(self._sockid) 
        if 0 != result:
            raise myError(self.getErrorString(result))
        return version
       
    def getControllerStatus(self):
        result, status = self._myhxp.ControllerStatusGet(self._sockid) 
        if 0 != result:
            return -1
        return status
       
    def getControllerStatusString(self,status):
        result, stateString = self._myhxp.ControllerStatusStringGet(self._sockid, status) 
        if 0 != result:
            raise myError(self.getErrorString(result))
        return stateString
       
    def getStatus(self):
        result, status = self._myhxp.GroupStatusGet(self._sockid, 'HEXAPOD')
        if 0 != result:
            return -1
        return status
       
    def getErrorString(self,error):
        result, errorString =  self._myhxp.ErrorStringGet(self._sockid, error) 
        if 0 != result:
            return "Error String: %d" % error
            #raise myError(self.getErrorString(result))
        return errorString
       
    def getStatusString(self,status):
        result, stateString =  self._myhxp.GroupStatusStringGet(self._sockid, status) 
        if 0 != result:
            raise myError(self.getErrorString(result))
        return stateString
       
    def homeSearch(self):
        if 42 == self.getStatus():
            result, errString =  self._myhxp.GroupHomeSearch(self._sockid,'HEXAPOD') 
            if 0 != result:
                raise myError(self.getErrorString(result))
        return self.getStatus()

    def killAll(self):
        result, errString = self._myhxp.KillAll(self._sockid) 
        if 0 != result:
            raise myError(self.getErrorString(result))
        return self.getStatus()

    def close(self):
        self._myhxp.TCP_CloseSocket(self._sockid) 
        return 0

    def getPositionCurrent(self):
        result, x,y,z,u,v,w = self._myhxp.GroupPositionCurrentGet(self._sockid,'HEXAPOD',6) 
        if 0 != result:
            raise myError(self.getErrorString(result))
        return x,y,z,u,v,w

    def getPositionSetpoint(self):
        result, x,y,z,u,v,w = self._myhxp.GroupPositionSetpointGet(self._sockid,'HEXAPOD',6) 
        if 0 != result:
            raise myError(self.getErrorString(result))
        return x,y,z,u,v,w

    def getPositionTarget(self):
        result, x,y,z,u,v,w = self._myhxp.GroupPositionTargetGet(self._sockid,'HEXAPOD',6) 
        if 0 != result:
            raise myError(self.getErrorString(result))
        return x,y,z,u,v,w

    def getCoordinates(self,sysin,sysout):
        result, x,y,z,u,v,w = self._myhxp.HexapodCoordinatesGet(self._sockid,'HEXAPOD',sysin,sysout,0.0,0.0,0.0,0.0,0.0,0.0) 
        if 0 != result:
            raise myError(self.getErrorString(result))
        return x,y,z,u,v,w

    def getCoordinatesSystem(self,sysname):
        result, x,y,z,u,v,w = self._myhxp.HexapodCoordinateSystemGet(self._sockid,'HEXAPOD',sysname) 
        if 0 != result:
            raise myError(self.getErrorString(result))
        return x,y,z,u,v,w

    def setCoordinatesSystem(self,sysname,x,y,z,u,v,w):
        result, errString = self._myhxp.HexapodCoordinateSystemSet(self._sockid,'HEXAPOD',sysname,x,y,z,u,v,w) 
        if 0 != result:
            raise myError(self.getErrorString(result))
        return self.getCoordinatesSystem(sysname)

    def moveAbsolute(self,sysname,x,y,z,u,v,w):
        result, errString = self._myhxp.HexapodMoveAbsolute(self._sockid,'HEXAPOD',sysname,x,y,z,u,v,w) 
        if 0 != result:
            raise myError(self.getErrorString(result))
        return self.getStatus()

    def moveIncremental(self,sysname,x,y,z,u,v,w):
        result, errString = self._myhxp.HexapodMoveIncremental(self._sockid,'HEXAPOD',sysname,x,y,z,u,v,w) 
        if 0 != result:
            raise myError(self.getErrorString(result))
        return self.getStatus()

    def moveIncrementalControl(self,sysname,traject,x,y,z):
        result, errString = self._myhxp.HexapodMoveIncrementalControl(self._sockid,'HEXAPOD',sysname,traject,x,y,z) 
        if 0 != result:
            raise myError(self.getErrorString(result))
        return self.getStatus()
       
    def moveIncrementalControlCorrected(self,sysname,traject,x,y,z, px =4.95 , ax =-0.65 ):
        if traject == "Rotation":
            correcX = (px * x + ax)*1e-3
            print("X correction", correcX)
        result, errString = self._myhxp.HexapodMoveIncremental(self._sockid,'HEXAPOD',sysname,correcX,0,0,0,0,0)    
        result, errString = self._myhxp.HexapodMoveIncrementalControl(self._sockid,'HEXAPOD',sysname,traject,x,y,z) 
        if 0 != result:
            raise myError(self.getErrorString(result))
        return self.getStatus()

    def kill(self):
        result, errString = self._myhxp.GroupKill(self._sockid,'HEXAPOD') 
        if 0 != result:
            raise myError(self.getErrorString(result))
        return self.getStatus()

    def initialize(self):
        if 0 == self.getStatus() or 7  == self.getStatus():
            result, errString = self._myhxp.GroupInitializeWithEncoderCalibration(self._sockid,'HEXAPOD')
            if 0 != result:
                raise myError(self.getErrorString(result))
        return self.getStatus()

# end class Hexapod()
# Class test, when called directly
if __name__ == "__main__":
    IPaddress = "192.168.254.254"
    IPport = 5001

    #myhxp = Hexapod(IPaddress,IPport)
    IPaddress = "192.168.254.254"
    IPport = 5001

    myhxp = Hexapod(IPaddress,IPport)

    print("version",myhxp.FirmwareVersionGet())

    ans = myhxp.getControllerStatus()
    print("controller status",ans,myhxp.getControllerStatusString(ans))

    ans = myhxp.getStatus()
    print("hexapod status",ans,myhxp.getStatusString(ans))

    #myhxp.killAll()

    ans = myhxp.getStatus()
    print("hexapod status",ans,myhxp.getStatusString(ans))

    ans = myhxp.initialize()
    print("hexapod status",ans,myhxp.getStatusString(ans))

    ans = myhxp.homeSearch()
    print("hexapod status",ans,myhxp.getStatusString(ans))

    ans = myhxp.getPositionCurrent()
    print("hexapod curpos",ans)

    ans = myhxp.getPositionSetpoint()
    print("hexapod setpoint",ans)

    ans = myhxp.getPositionTarget()
    print("hexapod target pos",ans)

    ans = myhxp.getCoordinates('Tool','Work')
    print("hexapod coord T-W",ans)

    ans = myhxp.getCoordinates('Work','Base')
    print("hexapod coord W-B",ans)

    ans = myhxp.getCoordinates('Tool','Base')
    print("hexapod coord T-B",ans)

# __oOo__