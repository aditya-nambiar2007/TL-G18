import { hash, randomBytes } from "crypto"

/**
 * Generation of a random 32 byte salt for password hashing
 * @returns Random 32 byte salt
 */
export const randomSalt = () => randomBytes(32).toString("hex")

/**
 * Generates a new ESP32 device password and salt.
 * @returns {Object} An object containing the password and salt for the new ESP32 device
 * @property {Buffer} password - The randomly generated password for the new ESP32 device
 * @property {Buffer} salt - The randomly generated salt for password hashing
 */
export const newESP32 = () => {
    const password = randomBytes(32).toString("hex");
    const salt = randomSalt().toString("hex");
    return { password, salt };
}

/**
 * Creates the hash of a password using the SHA-256 algorithm and a provided salt
 * @param {*} pwd 
 * @param {*} salt 
 * @returns {string} - The hashed password in hexadecimal format
 */
export const hashPassword = (pwd, salt)=>  hash('sha256', pwd+salt, 'hex');

/**
 * Compares a provided password with a stored hashed password
 * @param {pwd} password
 * @param {storedPwd} stored hashed password
 * @param {salt} salt
 * @returns {boolean} - True if the passwords match, false otherwise
 */
export const comparePassword = (pwd, storedPwd, salt) => hashPassword(pwd, salt) === storedPwd;