clear; clc; close all;

%% Configurazione Seriale
portaCOM = "COM8";       % <-- Sostituisci con la tua porta (es. "COM4" o "/dev/ttyACM0")
baudRate = 921600;       % Come impostato in MX_USART3_UART_Init / MX_USART2_UART_Init
maxPunti = 500;          % Finestra scorrevole sul grafico (500 campioni = 5 secondi)

s = serialport(portaCOM, baudRate);
configureTerminator(s, "CR/LF");
flush(s);

%% Setup Grafico Real-Time
fig = figure('Name', 'Telemetria Pendolo (Encoder)', 'NumberTitle', 'off');

subplot(2,1,1);
hTheta = animatedline('Color', 'b', 'LineWidth', 1.5);
ylabel('\theta [deg]');
title('Posizione Angolare Pendolo');
grid on;

subplot(2,1,2);
hOmega = animatedline('Color', 'r', 'LineWidth', 1.5);
ylabel('\omega [rad/s]');
xlabel('Tempo [s]');
title('Velocità Angolare Pendolo');
grid on;

% Buffer per salvare tutti i dati a fine sessione
logData = [];

disp("Acquisizione avviata. Chiudi la finestra del grafico per fermare...");

%% Loop di lettura
while ishandle(fig)
    if s.NumBytesAvailable > 0
        riga = readline(s);
        valori = str2double(split(riga, ','));
        
        % Verifica che il pacchetto contenga tutti i 9 campi validi
        if numel(valori) == 9 && all(~isnan(valori))
            t_sec     = valori(1) / 1000.0;     % ms -> s
            theta_rad = valori(2) / 100000.0;   % xPend[1] in rad
            omega_rad = valori(3) / 100000.0;   % xPend[0] in rad/s
            
            theta_deg = rad2deg(theta_rad);
            
            % Salvataggio in memoria
            logData(end+1, :) = [t_sec, theta_rad, theta_deg, omega_rad]; %#ok<SAGROW>
            
            % Aggiornamento linee
            addpoints(hTheta, t_sec, theta_deg);
            addpoints(hOmega, t_sec, omega_rad);
            
            % Scorrimento asse X
            if t_sec > (maxPunti * 0.01)
                subplot(2,1,1); xlim([t_sec - 5, t_sec]);
                subplot(2,1,2); xlim([t_sec - 5, t_sec]);
            end
            drawnow limitrate;
        end
    end
end

%% Pulizia e salvataggio
clear s;
disp("Porta seriale chiusa.");

if ~isempty(logData)
    T = array2table(logData, 'VariableNames', {'Tempo_s', 'Theta_rad', 'Theta_deg', 'Omega_rad_s'});
    disp("Dati salvati nella variabile workspace 'T'.");
end