function [error] = UT_OpenSys (ip, tcp_port, udp_port)
%
% [error] = UT_OpenSys (ip_address, tcp_port, udp_port)
% =====================================================
% 
% Abre la comunicación con el equipo, inicializa los recursos necesarios 
% para trabajar con la librería y carga la configuración por defecto.
% 
% Parametros de entrada:
%
%    (ip_address):  Dirección IP del equipo.
%
%    (tcp_port):    Puerto de comunicaciones para el canal de control TCP.
%
%    (udp_port):    Puerto de comunicaciones para el canal de datos UDP.
%                
% Parametros de salida:
%
%    (error):       Ver códigos de error.
 
error = -1;
nlib = 'apiut';
nlib_h = [nlib '.h'];
matlab_type = computer;
if strcmp(matlab_type,'PCWIN64') == 1
    nlib = [nlib '_x64'];
else
    nlib = [nlib '_x86'];
end
nlib_dll = [nlib '.dll'];
error = libisloaded (nlib);

if error ~= 1
   [notfound, warnings] = loadlibrary(nlib_dll, nlib_h);
   if length(warnings) > 0
       warnings
   end   
   error = libisloaded (nlib);
   if error ~= 1
      errordlg(['   Error: "' nlib_dll '" library was not loaded']);
      return;
   end
end

calllib(nlib,'UT_SetNoHardware', 1);
error = calllib(nlib,'UT_OpenSys', ip, tcp_port, udp_port);
disp([nlib_dll ' v' UT_InfoLibraryVersion()]);
disp(['APIMATH.DLL v' UT_InfoAPIMathVersion()]);
disp(['APIMATH.DLL Kernel v' UT_InfoMathLibraryVersion()]);
disp(['Firmware HW v' UT_GetDSC_HWVersion()]);
disp(['Firmware SW v' UT_GetDSC_SWVersion()]);
if (error < 0)
	errordlg(['   UT_OpenSys error:' int2str(error)])
end



