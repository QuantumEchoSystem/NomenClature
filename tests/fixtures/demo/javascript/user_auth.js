// User Authentication Module - demonstrates naming conventions in JavaScript

class UserAuth {
    constructor(config) {
        this.secretKey = config.secret;
        this.tokenExpiry = config.expiry;
        this.refreshTokens = new Map();
    }

    // Good naming: clear, descriptive
    async authenticateUser(username, password) {
        const hashedPassword = await this.hashPassword(password);
        const user = await this.findUserByUsername(username);
        
        if (!user || user.password !== hashedPassword) {
            return { success: false, error: 'Invalid credentials' };
        }
        
        const token = this.generateToken(user);
        await this.storeRefreshToken(user.id, token.refresh);
        
        return {
            success: true,
            accessToken: token.access,
            refreshToken: token.refresh
        };
    }

    async validateToken(token) {
        try {
            const decoded = await this.verifyToken(token);
            const user = await this.findUserById(decoded.userId);
            return { valid: true, user };
        } catch (error) {
            return { valid: false, error: error.message };
        }
    }

    async refreshUserToken(refreshToken) {
        const stored = await this.getStoredRefreshToken(refreshToken);
        if (!stored) {
            return { success: false, error: 'Invalid refresh token' };
        }
        
        const user = await this.findUserById(stored.userId);
        const newToken = this.generateToken(user);
        await this.updateRefreshToken(refreshToken, newToken.refresh);
        
        return {
            success: true,
            accessToken: newToken.access,
            refreshToken: newToken.refresh
        };
    }

    // Bad naming: abbreviations, unclear
    async auth(usr, pwd) {
        const h = await this.hash(pwd);
        const u = await this.findUsr(usr);
        
        if (!u || u.password !== h) {
            return { ok: false, err: 'Invalid credentials' };
        }
        
        const t = this.genToken(u);
        await this.storeRT(u.id, t.refresh);
        
        return {
            ok: true,
            at: t.access,
            rt: t.refresh
        };
    }

    async valToken(token) {
        try {
            const d = await this.verify(token);
            const u = await this.findUsrById(d.userId);
            return { ok: true, user: u };
        } catch (e) {
            return { ok: false, err: e.message };
        }
    }

    async refreshToken(rt) {
        const s = await this.getRT(rt);
        if (!s) {
            return { ok: false, err: 'Invalid refresh token' };
        }
        
        const u = await this.findUsrById(s.userId);
        const t = this.genToken(u);
        await this.updRT(rt, t.refresh);
        
        return {
            ok: true,
            at: t.access,
            rt: t.refresh
        };
    }

    // Private helpers with mixed naming
    async hashPassword(password) {
        // Simulate password hashing
        return `hashed_${password}_${this.secretKey}`;
    }

    async hash(pwd) {
        return this.hashPassword(pwd);
    }

    async findUserByUsername(username) {
        // Simulate database lookup
        return { id: 1, username, password: 'hashed_password_secret' };
    }

    async findUsr(usr) {
        return this.findUserByUsername(usr);
    }

    async findUserById(userId) {
        // Simulate database lookup
        return { id: userId, username: 'user' };
    }

    async findUsrById(uid) {
        return this.findUserById(uid);
    }

    generateToken(user) {
        return {
            access: `access_${user.id}_${Date.now()}`,
            refresh: `refresh_${user.id}_${Date.now()}`
        };
    }

    genToken(user) {
        return this.generateToken(user);
    }

    async storeRefreshToken(userId, token) {
        this.refreshTokens.set(token, { userId, createdAt: Date.now() });
    }

    async storeRT(uid, token) {
        return this.storeRefreshToken(uid, token);
    }

    async getStoredRefreshToken(token) {
        return this.refreshTokens.get(token);
    }

    async getRT(token) {
        return this.getStoredRefreshToken(token);
    }

    async updateRefreshToken(oldToken, newToken) {
        const data = this.refreshTokens.get(oldToken);
        this.refreshTokens.delete(oldToken);
        this.refreshTokens.set(newToken, data);
    }

    async updRT(oldToken, newToken) {
        return this.updateRefreshToken(oldToken, newToken);
    }

    async verifyToken(token) {
        // Simulate token verification
        return { userId: 1 };
    }

    async verify(token) {
        return this.verifyToken(token);
    }
}

// Export for use
module.exports = UserAuth;
