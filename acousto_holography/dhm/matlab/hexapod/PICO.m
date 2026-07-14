classdef PICO
    %PICOMOTORCONTROL Summary of this class goes here
    %   Detailed explanation goes here
    
    properties
        NPasm
        NPASMtype
        NP_USB
    end
    
    methods
        function obj = PICO()
            obj.NPasm = NET.addAssembly('C:\Program Files\New Focus\New Focus Picomotor Application\Bin\UsbDllWrap.dll');
            obj.NPASMtype = obj.NPasm.AssemblyHandle.GetType('Newport.USBComm.USB');
            obj.NP_USB = System.Activator.CreateInstance(obj.NPASMtype);
            obj.NP_USB.OpenDevices();
            
            querydata = System.Text.StringBuilder(64);
            obj.NP_USB.Query(1, '*IDN?', querydata);
            devInfo = char(ToString(querydata));
            fprintf(['Picomotor attached is ' devInfo '\n']);
        end
        
        function SetFrequency(obj,frequency)
            obj.NP_USB.Write(1,['1PR-10']); %e.g. relative move by -100 steps
        end
        
        function RelativeMove(obj,step)
            obj.NP_USB.Write(1,[sprintf('1PR%d',floor(step))]); %e.g. relative move by -100 steps
        end
    end
end

