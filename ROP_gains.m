function R = ROP_gains(Vmin, Vmax, RPM, Vdc)
% ROP_GANANCIAS_UNIFICADO  Ganancias ROP, limites, torque y grafica.
%
% USO:
%   R = ROP_ganancias_unificado(0, 24, 1000, 24);
%   R = ROP_ganancias_unificado(3, 16, 500, 24);
%   R = ROP_ganancias_unificado();  % entradas por teclado y grafica
%
% ENTRADAS LIBRES (en este orden):
%   Vmin  : limite inferior del voltaje de control [V]
%   Vmax  : limite superior del voltaje de control [V]
%   RPM   : velocidad deseada [rev/min]
%   Vdc   : alimentacion disponible [V]
%
% MODELO ORIGINAL (sin agregar caidas de escobillas ni otros terminos):
%   J*omega_dot = -D*omega + tau_L + G*v_a
%   G = Kt/Ra;  D = b + Kt*Ke/Ra
%   kappa = (tau_L0 - D*omega_deseada)/G
%   -Splus-kappa < v_a < Sminus-kappa
%
% DATOS CONSERVADOS DEL ARDUINO (NO identificados aqui experimentalmente):
Ra = 0.6;         % [ohm]       valor usado en el Arduino
Kt = 0.11505;     % [N*m/A]     valor usado en el Arduino
Ke = 0.11505;     % [V*s/rad]   valor usado en el Arduino
%
% PARAMETROS DE FORMA FIJOS POR ELECCION DE DISENO:
beta    = 2;    % tanh; elegido, no obtenido desde las RPM
mu      = 0.5;    % peso del termino de raices; elegido
a_minus = 2.0;    % transicion izquierda; elegido
a_plus  = 2.0;    % transicion derecha; elegido
epsilon = 0.01;   % suavizado de las raices; elegido
%
% FRICCION VISCOSA (DATO DE REFERENCIA DE LA FAMILIA 3528):
%   Fi = 0.14 lb*in/kRPM, hoja de datos de la serie 3528.
%   NO verificado especificamente para la variante MH3528-640A.
Fi = 0.14;                                       % [lb*in/kRPM]
b = Fi*0.112984829/(1000*2*pi/60);             % [N*m*s/rad]
%
% HIPOTESIS DE MODELADO, NO MEDIDA:
tau_L0 = 0;      % [N*m] torque externo nominal nulo
% Convencion del articulo: tau_L negativo = torque resistente.
% No se incluye caida de voltaje en escobillas.
% J e Imax no estan identificados aqui: no se garantiza seguridad termica,
% limite de corriente ni rechazo transitorio de perturbaciones.

%% 1. Entrada por teclado (opcional) y validacion
% Con 4 argumentos: funcion directa. Con 0 argumentos: pregunta en consola.
if nargin == 0
    Vmin = input('Vmin [V] (predeterminado 0): ');
    if isempty(Vmin), Vmin = 0; end
    Vmax = input('Vmax [V] (predeterminado 24): ');
    if isempty(Vmax), Vmax = 24; end
    Vdc = input('Vdc [V] (predeterminado 24): ');
    if isempty(Vdc), Vdc = 24; end
    RPM = input('RPM deseadas (predeterminado 1000): ');
    if isempty(RPM), RPM = 1000; end
elseif nargin ~= 4
    error(['Uso: ROP_ganancias_unificado(Vmin, Vmax, RPM, Vdc) ', ...
           'o ROP_ganancias_unificado()']);
end
x = {Vmin, Vmax, RPM, Vdc};
for i = 1:numel(x)
    xi = x{i};
    if ~isnumeric(xi) || ~isscalar(xi) || ~isreal(xi) || ~isfinite(xi)
        error('Vmin, Vmax, RPM y Vdc deben ser numeros reales escalares finitos.');
    end
end
if Vdc <= 0 || Vmin < 0 || Vmin >= Vmax || Vmax > Vdc
    error('Rango incompatible: se requiere 0 <= Vmin < Vmax <= Vdc, Vdc > 0.');
end
if RPM <= 0
    error('RPM debe ser positiva para este diseno unidireccional.');
end
if a_minus ~= a_plus
    error('Este diseno mantiene a_minus = a_plus, como el Arduino.');
end

%% 2. Modelo y voltaje de equilibrio
omega = RPM*(2*pi/60);                % [rad/s]
G = Kt/Ra;                            % [N*m/V]
D = b + Kt*Ke/Ra;                    % [N*m*s/rad]
kappa = (tau_L0-D*omega)/G;         % [V]
Veq = -kappa;                        % [V]

if ~(Vmin < Veq && Veq < Vmax)
    error(['Rango incompatible: Veq = %.6f V, fuera de (%.6f, %.6f) V. ', ...
           'No se cumple el punto de equilibrio del modelo.'],Veq,Vmin,Vmax);
end

%% 3. Margenes ROP y ganancias
Splus = Veq-Vmin;                     % [V] margen inferior
Sminus = Vmax-Veq;                    % [V] margen superior

a = a_minus;                          % a_minus = a_plus = a
Delta = 0;                            % con a_minus = a_plus
B = 2*mu*a;
A = (Splus+Sminus)/2 - B;
if A <= 0 || Splus <= B || Sminus <= B
    error(['Rango incompatible con los parametros de FORMA FIJOS: ', ...
           'se requiere A > 0 y Splus, Sminus > 2*mu*a = %.6f V. ', ...
           'Esto no prueba inestabilidad global.'],B);
end

t = (Splus-Sminus)/(2*A);             % t = tanh(beta*alpha)
if abs(t) >= 1
    error('Rango incompatible: no existe alpha real y finito.');
end
alpha = atanh(t)/beta;
delta = A*t;
rho = A*beta*(1-t^2) + 2*mu*a/sqrt(a^2+epsilon);
if ~isfinite(rho) || rho <= 0
    error('La pendiente local rho no es positiva y finita.');
end

%% 4. Comprobacion independiente de las asintotas de saturacion
Splus_ver = A*(1+tanh(beta*alpha)) + 2*mu*a;
Sminus_ver = A*(1-tanh(beta*alpha)) + 2*mu*a;
Vmin_ver = -Splus_ver-kappa;
Vmax_ver =  Sminus_ver-kappa;
tol = 1e-8*max(1,Vdc);
if abs(Vmin_ver-Vmin) > tol || abs(Vmax_ver-Vmax) > tol
    error('Error numerico al reconstruir las saturaciones ROP.');
end

%% 5. Intervalo teorico de torque perturbador (regimen permanente)
% En equilibrio a omega deseada: tau_L = D*omega - G*v_a.
% Con tau_L0 = 0: -G*Sminus < tau_L < G*Splus.
tau_L_min = tau_L0-G*Sminus;        % [N*m], limite resistente (negativo)
tau_L_max = tau_L0+G*Splus;         % [N*m], limite favorable (positivo)
T_res_max = abs(tau_L_min);          % [N*m], magnitud resistente
I_en_Vmax = (Vmax-Ke*omega)/Ra;      % [A], modelo del articulo (sin escobillas)

duty_min = Vmin/Vdc;
duty_eq = Veq/Vdc;
duty_max = Vmax/Vdc;

%% 6. Resultados de salida
R = struct( ...
    'Vmin',Vmin,'Vmax',Vmax,'RPM',RPM,'Vdc',Vdc, ...
    'Ra',Ra,'Kt',Kt,'Ke',Ke,'Fi_lb_in_kRPM',Fi,'b',b,'tau_L0',tau_L0, ...
    'omega',omega,'G',G,'D',D,'kappa',kappa,'Veq',Veq, ...
    'Splus',Splus,'Sminus',Sminus, ...
    'A',A,'beta',beta,'mu',mu,'a_minus',a_minus,'a_plus',a_plus, ...
    'epsilon',epsilon,'alpha',alpha,'delta',delta,'Delta',Delta,'rho',rho, ...
    'Vinf_rop',Vmin_ver,'Vsup_rop',Vmax_ver, ...
    'tau_L_min_Nm',tau_L_min,'tau_L_max_Nm',tau_L_max, ...
    'torque_resistente_max_magnitud_Nm',T_res_max, ...
    'I_en_Vmax_A',I_en_Vmax, ...
    'duty_min',duty_min,'duty_eq',duty_eq,'duty_max',duty_max);

%% 7. Imprimir calculos y parametros listos para Arduino
fprintf('\n======= DISENO ROP =======\n');
fprintf('Entradas: Vmin=%.6f V | Vmax=%.6f V | RPM=%.2f | Vdc=%.3f V\n', ...
    Vmin,Vmax,RPM,Vdc);
fprintf('DATOS Arduino: Ra=%.5f ohm | Kt=%.5f N*m/A | Ke=%.5f V*s/rad\n', ...
    Ra,Kt,Ke);
fprintf('REFERENCIA serie 3528: Fi=%.4f lb*in/kRPM -> b=%.9f N*m*s/rad\n',Fi,b);
fprintf('  (b no confirmado para la variante MH3528-640A)\n');
fprintf('HIPOTESIS: tau_L0=%.4f N*m; SIN caida de escobillas\n',tau_L0);
fprintf('FIJOS: beta=%.4f, mu=%.4f, a-=%.4f, a+=%.4f, epsilon=%.4f\n', ...
    beta,mu,a_minus,a_plus,epsilon);
fprintf('omega*=%.6f rad/s | G=%.8f N*m/V | D=%.8f N*m*s/rad\n',omega,G,D);
fprintf('kappa=%.8f V | Veq=%.8f V\n',kappa,Veq);
fprintf('S+=%.8f V | S-=%.8f V\n',Splus,Sminus);
fprintf('A=%.8f | alpha=%.8f | delta=%.8f | rho=%.8f\n',A,alpha,delta,rho);
fprintf('Saturacion ROP verificada: %.8f < v_a < %.8f V\n',Vmin_ver,Vmax_ver);
fprintf('Duty: min %.2f %% | equilibrio %.2f %% | max %.2f %%\n', ...
    100*duty_min,100*duty_eq,100*duty_max);
fprintf('Torque perturbador: %.8f < tau_L < %.8f N*m\n',tau_L_min,tau_L_max);
fprintf('Torque resistente limite: %.8f N*m (magnitud %.8f N*m)\n', ...
    tau_L_min,T_res_max);
fprintf('Corriente ideal en Vmax: %.6f A (Imax NO verificada)\n',I_en_Vmax);
fprintf('NOTA: el torque es un limite estacionario del modelo, no un valor seguro garantizado.\n');

fprintf('\n--- PARAMETROS PARA ARDUINO ---\n');
fprintf('const float kappa = %.7ff;\n',kappa);
fprintf('const float A = %.7ff;\n',A);
fprintf('const float beta = %.7ff;\n',beta);
fprintf('const float mu = %.7ff;\n',mu);
fprintf('const float a = %.7ff;\n',a);
fprintf('const float alpha = %.7ff;\n',alpha);
fprintf('const float epsilon = %.7ff;\n',epsilon);

%% 8. Grafica del ROP (se conserva la grafica de ROP_motor_DC.m)
% gamma = G*integral(omega - omega_deseada) dt
extension_gamma = max([40,abs(alpha)+30,max(a_minus,a_plus)+30]);
gamma = linspace(-extension_gamma,extension_gamma,2001);
Phi_prima = A*tanh(beta*(gamma-alpha)) + delta + ...
    mu*(sqrt((gamma+a_minus).^2+epsilon) - ...
        sqrt((gamma-a_plus).^2+epsilon) - Delta);
v_a = -Phi_prima-kappa;

figure('Name','Controlador ROP - Motor DC','Color','w');
h_rop = plot(gamma,v_a,'b','LineWidth',2); hold on;
h_min = yline(Vmin,'r--','Vmin','LineWidth',1.2);
h_max = yline(Vmax,'r--','Vmax','LineWidth',1.2);
h_eq  = yline(Veq,'k:','Veq','LineWidth',1.2);
h_point = plot(0,Veq,'ko','MarkerFaceColor','k');
grid on; box on;
xlabel('\gamma = G\int(\omega-\omega^*)dt');
ylabel('v_a [V]');
title(sprintf('Controlador ROP: %.1f rpm | Vmin=%.2f V, Vmax=%.2f V', ...
    RPM,Vmin,Vmax));
legend([h_rop,h_min,h_max,h_eq,h_point], ...
    {'v_a(\gamma)','Vmin','Vmax','Veq','Equilibrio'},'Location','best');
end
