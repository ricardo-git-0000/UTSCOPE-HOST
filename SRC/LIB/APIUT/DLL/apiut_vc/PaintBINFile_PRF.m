fid = fopen('prf_trigger.bin','rb');

% Leo el caracter de control
format_type = fread(fid,1,'uint16');
switch format_type
    case 4660     % Little Endian
        
    case 13330    % Big Endian
        fclose(fid);
        fid = fopen(archivo,'rb','b');
        format_type = fread(fid,1,'uint16');
        if format_type ~= 4660
            error('Format File Error');
            return;
        end
    otherwise
        error('Format File Error');
        return;
end

% Time
str_size = fread(fid, 1, 'int32');
date_time = fread(fid, str_size, 'char');
disp(sprintf('%s',char(date_time)));

% Signal Range Max. Amplitude
max_signal = fread(fid, 1, 'int32');

% Signal Range Min. Amplitude
min_signal = fread(fid, 1, 'int32');

% Acquisitions Number
n_acquisitions = fread(fid, 1, 'int32');

% Focal Law Number
n_focal_law = fread(fid, 1, 'int32');

for i=1:n_acquisitions

    for j=1:n_focal_law

        % A-Scan Signals Number
        n_ascan = fread(fid, 1, 'int32');

        % Samples Number
        n_samples = fread(fid, 1, 'int32');

        % Focal Law Image Size
        image_size = fread(fid, 1, 'int32');

        % Focal Law Image
        data_file = num2cell((fread(fid, image_size, 'int16'))');

        if (image_size > 0)
            img = zeros(n_samples, n_ascan);
            data = cell2mat(data_file);
            for k=1:32            
                img(:,k) = data(k:32:end)';
            end

            subplot(2,1,1)        
            pcolor(img);
            shading interp;
            title(sprintf('Acquisition %d/%d (Focal Law: %d/%d)', i, n_acquisitions, j, n_focal_law));
            drawnow();

            subplot(2,1,2)
            plot(img);
            ymin = min_signal;
            ymax = max_signal;
            drawnow();        
%             pause(0.2)
        end 
    end    
end
        
fclose(fid);
