TARGETS = rm500u_send_sms rm500u_phone_call

.PHONY: $(TARGETS)

all: $(TARGETS)

rm500u_send_sms:rm500u_send_sms.c
	$(CROSS_COMPILE)gcc -Wall $< -o $@

rm500u_phone_call:rm500u_phone_call.c
	$(CROSS_COMPILE)gcc -Wall $< -o $@

clean:
	rm -f rm500u_send_sms rm500u_phone_call
