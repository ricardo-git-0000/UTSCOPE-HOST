function [bin] = PaintBINFile (file)

fid = fopen(file,'rb');

bin = repmat(struct(	'date_time', [], ...
                        'max_signal', 0, ...
						'min_signal', 0, ...
						'n_focal_law', 0, ...
						'n_ascan', [], ...
						'n_samples', [], ...
						'image_size', [], ...
						'data', {{}}), 1, 1);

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
bin.date_time = fread(fid, str_size, 'char');
disp(sprintf('%s',char(bin.date_time)));

% Signal Range Max. Amplitude
bin.max_signal = fread(fid, 1, 'int32');

% Signal Range Min. Amplitude
bin.min_signal = fread(fid, 1, 'int32');

% Focal Law Number
bin.n_focal_law = fread(fid, 1, 'int32');

for i=1:bin.n_focal_law

    % A-Scan Signals Number
    bin.n_ascan(i) = fread(fid, 1, 'int32');

    % Samples Number
    bin.n_samples(i) = fread(fid, 1, 'int32');

    % Focal Law Image Size
    bin.image_size(i) = fread(fid, 1, 'int32');

    % Focal Law Image
    bin.data{i} = num2cell((fread(fid, bin.image_size(i), 'int16'))');
    
    if (bin.image_size(i) > 0)
        img = zeros(bin.n_samples(i),bin.n_ascan(i));
        data = cell2mat(bin.data{i});
        for j=1:32            
            img(:,j) = data(j:32:end)';
        end
        
        subplot(2,1,1)        
        pcolor(img);
        shading interp;
        title(sprintf('Focal Law: %d/%d', i, bin.n_focal_law));
        drawnow();
        
        subplot(2,1,2)
        plot(img);
        ymin = bin.min_signal;
        ymax = bin.max_signal;
%         xmin = 0;            
%         axis([xmin bin.n_samples(i)* bin.n_ascan(i) ymin ymax]);
        drawnow();        
        pause(0.2)
    end 
    
end

% if (bin.image_size(i) > 0)
%     figure
% %     subplot(2,1,2)
%     plot(cell2mat(bin.data{i}));
%     drawnow();
% end
        
fclose(fid);

end