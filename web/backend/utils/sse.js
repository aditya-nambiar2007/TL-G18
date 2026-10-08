let clients = [];

const sseHandler = (req, res) => {
    res.setHeader("Content-Type", "text/event-stream");
    res.setHeader("Cache-Control", "no-cache");
    res.setHeader("Connection", "keep-alive");
    res.setHeader("Access-Control-Allow-Origin", "*");
    res.flushHeaders();
    res.write(`data: ${JSON.stringify({ message: "Connected to SSE stream" })}\n\n`);

    const clientId = Date.now();
    clients.push({ id: clientId, res });

    req.on("close", () => {
        clients = clients.filter(client => client.id !== clientId);
        res.end();
    });
};

const notifyParkingSlotChange = (slotId, status) => {
    const message = `event: spot_update\ndata: ${JSON.stringify({
        slotId,
        occupied: status === "Filled",
        timestamp: new Date().toISOString()
    })}\n\n`;
    clients.forEach(client => client.res.write(message));
};

export { sseHandler, notifyParkingSlotChange };