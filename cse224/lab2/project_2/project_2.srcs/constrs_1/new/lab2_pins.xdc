# SW0 -> E, SW1 -> A0, SW2 -> A1
set_property -dict { PACKAGE_PIN J15 IOSTANDARD LVCMOS33 } [get_ports {E}]
set_property -dict { PACKAGE_PIN L16 IOSTANDARD LVCMOS33 } [get_ports {A0}]
set_property -dict { PACKAGE_PIN M13 IOSTANDARD LVCMOS33 } [get_ports {A1}]

# LED0-LED3 -> D0-D3
set_property -dict { PACKAGE_PIN H17 IOSTANDARD LVCMOS33 } [get_ports {D0}]
set_property -dict { PACKAGE_PIN K15 IOSTANDARD LVCMOS33 } [get_ports {D1}]
set_property -dict { PACKAGE_PIN J13 IOSTANDARD LVCMOS33 } [get_ports {D2}]
set_property -dict { PACKAGE_PIN N14 IOSTANDARD LVCMOS33 } [get_ports {D3}]