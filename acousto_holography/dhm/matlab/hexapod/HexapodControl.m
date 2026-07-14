hxp = HXP50('192.168.254.254', 5001);

hxp.HomeSearch();

hxp.MoveRelative(0.1,0,0,0,0,0);
%%
hxp = HXP50('192.168.254.254', 5001);
%%
hxp.HomeSearch();
%%
hxp.MoveRelative(-3,0,0,0,0,0);
%%
hxp.MoveRelative(-0.05,0,0,0,0,0);
%%
pico = PICO();
%%
pico.RelativeMove(-50);