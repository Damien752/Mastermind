import React, { useState, useEffect } from 'react';
import { base44 } from '@/api/base44Client';
import { motion } from 'framer-motion';

import MainMenu from '../components/mastermind/MainMenu';
import BaseGame from '../components/mastermind/BaseGame';
import AdvancedSettings from '../components/mastermind/AdvancedSettings';
import GameRules from '../components/mastermind/GameRules';
import LoadGame from '../components/mastermind/LoadGame';
import Leaderboard from '../components/mastermind/Leaderboard';

const COLORS = [
    { id: 0, name: 'Rouge', color: 'bg-red-600', textColor: 'text-red-600' },
    { id: 1, name: 'Vert', color: 'bg-green-600', textColor: 'text-green-600' },
    { id: 2, name: 'Jaune', color: 'bg-yellow-500', textColor: 'text-yellow-500' },
    { id: 3, name: 'Bleu', color: 'bg-blue-600', textColor: 'text-blue-600' },
    { id: 4, name: 'Blanc', color: 'bg-white border-2 border-gray-400', textColor: 'text-gray-600' },
    { id: 5, name: 'Noir', color: 'bg-black', textColor: 'text-black' }
];

export default function Mastermind() {
    const [user, setUser] = useState(null);
    const [currentView, setCurrentView] = useState('menu');
    const [gameConfig, setGameConfig] = useState(null);

    useEffect(() => {
        const loadUser = async () => {
            const currentUser = await base44.auth.me();
            setUser(currentUser);
        };
        loadUser();
    }, []);

    const startBaseGame = () => {
        setGameConfig({
            mode: 'base',
            difficulty: 'base',
            numColors: 4,
            codeLength: 4,
            maxAttempts: 10,
            allowRepetition: false,
            timed: false,
            timePerAttempt: 0
        });
        setCurrentView('game');
    };

    const startAdvancedGame = (config) => {
        setGameConfig({
            mode: 'avance',
            ...config
        });
        setCurrentView('game');
    };

    const loadSavedGame = (savedGame) => {
        setGameConfig(savedGame);
        setCurrentView('game');
    };

    const returnToMenu = () => {
        setCurrentView('menu');
        setGameConfig(null);
    };

    if (!user) {
        return (
            <div className="min-h-screen bg-gradient-to-br from-indigo-600 via-purple-600 to-pink-600 flex items-center justify-center">
                <div className="text-white text-xl">Chargement...</div>
            </div>
        );
    }

    return (
        <div className="min-h-screen bg-gradient-to-br from-indigo-600 via-purple-600 to-pink-600">
            {currentView === 'menu' && (
                <MainMenu
                    onStartBase={startBaseGame}
                    onStartAdvanced={() => setCurrentView('advanced')}
                    onLoadGame={() => setCurrentView('load')}
                    onShowRules={() => setCurrentView('rules')}
                    onShowLeaderboard={() => setCurrentView('leaderboard')}
                />
            )}

            {currentView === 'game' && gameConfig && (
                <BaseGame
                    config={gameConfig}
                    colors={COLORS}
                    user={user}
                    onReturnToMenu={returnToMenu}
                />
            )}

            {currentView === 'advanced' && (
                <AdvancedSettings
                    onStartGame={startAdvancedGame}
                    onBack={returnToMenu}
                />
            )}

            {currentView === 'rules' && (
                <GameRules onBack={returnToMenu} />
            )}

            {currentView === 'load' && (
                <LoadGame
                    onLoadGame={loadSavedGame}
                    onBack={returnToMenu}
                />
            )}

            {currentView === 'leaderboard' && (
                <Leaderboard onBack={returnToMenu} />
            )}
        </div>
    );
}
