data = jsondecode(fileread('logs/log_20261230_185835.json'));

t = [data.stm_tick_ms]' / 1000;
t = t - t(1);
y = [data.value]';
y = y - 304;
u = [data.pwm]';

figure;
plot(t, u);
hold on;
plot(t, y);