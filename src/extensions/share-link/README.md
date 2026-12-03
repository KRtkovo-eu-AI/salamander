<!--
| Date | Summary | Reason | Ticket | Model |
| 2026-12-02 | Describe how to configure and use Share Link. | The package needs a service contract before a file can be uploaded. | https://github.com/KRtkovo-eu-AI/salamander/issues/878 | Grok 4.7 |
-->

# Share Link

Share Link uploads one file to an HTTPS service you configure, then shows the returned link and a QR code. It does not host files, and it does not upload a folder or several files.

1. Choose **Configure file sharing**.
2. Enter the service address, for example `https://share.example.com/upload`. Leave the bearer token empty when the service does not require one.
3. The service must accept one `POST` whose body is the raw file. The file name is sent in `X-File-Name`. A saved token is sent as `Authorization: Bearer`. The response is either `{"url":"https://..."}` or the `https` link alone.
4. Focus or select one file and choose **Share file**. Confirm the path and the service. Nothing is uploaded before that confirmation.
5. The result window shows the link. **Copy link** copies it and then opens the QR code in the viewer. **Show QR code** opens only the code. **Close** keeps the link for **Show share QR code**.

A cancelled upload, a network error, or a response without an `https` link does not create a link. A link that is too long for a QR code can still be copied.
