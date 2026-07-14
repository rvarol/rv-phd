function y = ObjectiveFunction(x)
    % GIRDILER
    % x(1): Baski hizi
    % x(2): Freze ucunun capi
    % x(3): Levha kalinligi
    
    % CIKTILAR
    % y: Toplam kar
    
    V = x(1); % Baski hizi
    r = x(2); % Freze ucunun capi
    h = x(3); % Levha kalinligi
    
    I = 20; % Birim ürün basina elde edilen kar
    
    n = 480 * V; % Basarili veya basarisiz üretilen toplam ürün
    f_0 = 0.5 * V; % Baski hizindan kaynaklanan fire orani
    
    C_1 = 1.2*r.^1.4; % Freze ucu maliyeti
    f_1 = 5 + 0.075*r; % Freze ucundan kaynaklanan fire orani
    
    C_2 = 4*h; % Bakir levha maliyeti
    f_2 = 5+0.075*h; % Bakir levhadan kaynaklanan fire orani
    
    C_1 = 0;
    C_2 = 0;
        
    p = (1-f_0) * (1-f_1) * (1-f_2); % Basarim orani
    C = n * (C_1 + C_2); % Toplam maliyet
    
    y = -(n*p*I-C); % Toplam kar
end