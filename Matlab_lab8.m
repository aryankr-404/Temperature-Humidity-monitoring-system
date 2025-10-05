% MATLAB Script to Plot DHT22 Temperature and Humidity Data in Real-Time
clc;
clear;

% Configure Serial Port (Change 'COM5' to your port name)
serialPort = 'COM4';
baudRate = 9600;
s = serialport(serialPort, baudRate);

% Wait for Serial Connection
disp('Waiting for data from PSoC...');
pause(2); % Allow time for connection setup

% Create Figure for Real-Time Plot
figure('Name', 'DHT22 Sensor Data', 'NumberTitle', 'off');

% Temperature Plot
subplot(2, 1, 1);
tempPlot = animatedline('Color', 'r', 'LineWidth', 2);
ylabel('Temperature (°C)');
title('Real-Time DHT22 Sensor Data');
grid on;

% Humidity Plot
subplot(2, 1, 2);
humiPlot = animatedline('Color', 'b', 'LineWidth', 2);
ylabel('Humidity (%)');
xlabel('Time (s)');
grid on;

% Initialize Time Reference
start_time = datetime('now');

% Continuous Data Reading Loop
while ishandle(tempPlot)
    % Check for Available Data
    if s.NumBytesAvailable > 0
        try
            % Read and Display Raw Data
            data = readline(s);
            disp(['Raw Data: ', data]);

            % Parse Data (Expected Format: "T:25.5C H:60.0%")
            tokens = regexp(data, 'T:(\d+\.?\d*)C H:(\d+\.?\d*)%', 'tokens');

            if ~isempty(tokens)
                % Extract Temperature and Humidity
                temp = str2double(tokens{1}{1});
                humi = str2double(tokens{1}{2});

                % Compute Elapsed Time
                current_time = seconds(datetime('now') - start_time);

                % Update Plots
                addpoints(tempPlot, current_time, temp);
                addpoints(humiPlot, current_time, humi);

                % Refresh Display
                drawnow limitrate;

                % Log Data to Console
                fprintf('Temperature: %.1f°C, Humidity: %.1f%%\n', temp, humi);
            end
        catch err
            warning('Error reading data: %s', err.message);
        end
    end
end

% Cleanup
delete(s);
disp('Serial connection closed.');