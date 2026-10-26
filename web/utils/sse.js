let clients = [];
let nextClientId = 0;

const sseHandler = (req, res, getSlots = () => ({})) => {
    res.setHeader("Content-Type", "text/event-stream");
    res.setHeader("Cache-Control", "no-cache, no-transform");
    res.setHeader("Connection", "keep-alive");
    res.flushHeaders();

    const clientId = ++nextClientId;
    clients.push({ id: clientId, res });

    res.write(`event: slot_snapshot\ndata: ${JSON.stringify({ slots: getSlots() })}\n\n`);

    const heartbeat = setInterval(() => {
        res.write(": keep-alive\n\n");
    }, 25000);

    res.on("close", () => {
        clearInterval(heartbeat);
        clients = clients.filter(client => client.id !== clientId);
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